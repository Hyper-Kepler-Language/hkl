# Contributing to hkl

This is how the compiler is built from its source, how it is tested, and how a release
is made. The language itself is described in [SPEC.md](SPEC.md).

## The repositories

Everything is under [Hyper-Kepler-Language](https://github.com/Hyper-Kepler-Language)
on GitHub. hkl holds the others as submodules.

| Repository | What it holds | In hkl |
|---|---|---|
| [hkl](https://github.com/Hyper-Kepler-Language/hkl) | the compiler (`src/`), the specification (`SPEC.md`), the tests, the build and release scripts | |
| [hkl-stdlib](https://github.com/Hyper-Kepler-Language/hkl-stdlib) | the standard library, one file per module, and `builtin.hkl`, the runtime | `std/` |
| [hkl-lsp](https://github.com/Hyper-Kepler-Language/hkl-lsp) | the language server and the VS Code extension | `lsp/` |
| [examples](https://github.com/Hyper-Kepler-Language/examples) | programs from `hello.hkl` to a web server, and libraries | `examples/` |
| [hkl-llvm-bootstrap](https://github.com/Hyper-Kepler-Language/hkl-llvm-bootstrap) | the compiler of each release as LLVM IR, so that clang alone can build it | `bootstrap/` |

`git clone --recursive` fetches `std/`, `lsp/` and `examples/`; after a plain clone,
`git submodule update --init` does. `bootstrap/` is not fetched by default (see below).

`SPEC.md` is the single source of truth for the language. A change of the language is
a change of the spec, of the compiler and of the tests together.

## Building the compiler

You need git and clang. On Windows the scripts are PowerShell (`.ps1`), elsewhere
`sh` (`.sh`).

```sh
git clone --recursive https://github.com/Hyper-Kepler-Language/hkl.git
cd hkl
./bootstrap.sh                   # Windows: .\bootstrap.ps1
build/hklc run examples/hello.hkl
```

The compiler is written in hkl, so it takes a compiler to build it: that of the
release named in the file `stage0`. This is stage 0. The bootstrap script builds the
compiler from `src/` with it (stage 1), and that compiler builds itself into
`build/hklc` (stage 2).

Stage 0 comes from one of two places:

- the submodule `bootstrap/` (hkl-llvm-bootstrap), when it is checked out at the
  release that `stage0` names: the compiler of that release as LLVM IR, which clang
  builds. Nothing is downloaded. `git submodule update --init --checkout bootstrap`
  fetches it, and the script moves it to the right tag if it can;
- otherwise the archive of the release for this system, downloaded once into
  `build/stage0/<tag>/` and checked against the SHA-256 that `stage0` lists for it.
  `HKL_REPO` names another repository to download from.

`stage0` is one line with the tag of the release, then the SHA-256 of each of its
archives, as in its `SHA256SUMS`. So `src/` uses only what the language and the
standard library of that release have: something new is used in the compiler once a
release has it. After each release, `stage0` moves on to it.

To try a change of the standard library without building the compiler anew, point it
at the checkout: `HKL_STD=std build/hklc run program.hkl`. The compiler carries the
standard library inside itself otherwise.

## Running the tests

```sh
./test.sh                    # Windows: .\test.ps1
./test.sh --accept           # .\test.ps1 -Accept: write what the compiler does now to the .expect files
./test.sh switch             # .\test.ps1 -Only switch: the cases whose name contains "switch"
./test.sh --sanitize address # .\test.ps1 -Sanitize address: the cases, with AddressSanitizer
```

- `tests/cases` holds programs, each a file `name.hkl` or a directory `name` with a
  `main.hkl`, and next to it `name.expect`: what `hklc check` prints for it and, for a
  program that is run, what it prints and how it ends. `tests/runner.hkl` runs all of
  them, several at a time, and runs every program with the leak check on
  (`HKL_LEAK_CHECK=1`). With `--accept` it writes the `.expect` files anew; look at
  the changes with `git diff` before you keep them. A new case gets its `.expect`
  that way.
- `tests/expand` holds, for some of the cases, what `hklc expand` prints of them: the
  program as its annotations build it. The script compares it with `name.expect`;
  after a change, write it anew with `build/hklc expand tests/cases/name.hkl`.
- The script then checks that the compiler accepts every example in `examples/`,
  and every file of `std/` for every target (`hklc check --all-targets`), so that a
  mistake in a branch of `when` for another system is found on any machine; std
  writes what differs between systems as "Declarations for some targets: `when`" in
  `SPEC.md` says. It runs `tests/libraries.sh` (`tests/libraries.ps1`): libraries
  built by `hklc` and used from C and from hkl; `tests/bind.sh` (`tests/bind.ps1`): `hklc bind` makes a
  package of `tests/bind/mapping/mapping.h` and checks its layouts against C, and a
  program calls `mapping.c` through it. raw.hkl differs between systems (`long`,
  `char`, how C types an enum), so it is compared with `raw-windows.expect` or
  `raw-linux.expect`; after a change to what `bind` writes, copy the new one from
  `build/bind` and look at the difference before you keep it. It also binds for the
  other one of those two systems with `--target`, which writes `raw.linux-x64.hkl`
  or `raw.windows-x64.hkl`, and compares that with its `.expect` too;
  `tests/targets.sh` (`tests/targets.ps1`): a package with a file of `raw` for some
  targets only, checked and turned into IR for several with `--target`, so that
  every target is asked for on every machine, and a program with `when` whose branch
  for Linux has a mistake, which `check --all-targets` finds on every machine;
  `tests/packages.sh`
  (`tests/packages.ps1`): packages taken with git from repositories that it makes,
  with tags, reached with `file://`, and `hklc import` with `HKL_COMMON` pointing at
  them, and `hklc new`: the files it writes, byte for byte, and the program in them. It
  needs `git`, and no network; and
  `tests/cache.sh` (`tests/cache.ps1`): programs in `tests/cache` whose files change
  between checks, each checked with the cache of checked units and without it.
- `HKL_CACHE_VERIFY=1 ./test.sh` runs everything with the cache of checked units
  verified: each program is checked anew and with the cache in three ways, and any
  difference in a message or in the generated code is an error. Run it after changing
  the type checker, the borrow checker or what the cache keeps.
- It builds the compiler first if `build/hklc` is not there. After changing the
  compiler, run the bootstrap script, then the tests.
- With `--sanitize address` (`-Sanitize address`), only the cases are run, and every
  program that is run is built with `--sanitize address` (see "The sanitizer" in
  `SPEC.md`). It must still do what its `.expect` says, and a report of the sanitizer
  fails the case whatever else it does. `--sanitize thread` does the same with
  ThreadSanitizer, on Linux and macOS. Linux needs the runtimes of the sanitizers
  beside clang (the package `libclang-rt-dev` on Ubuntu); the LLVM of Windows has the
  one of AddressSanitizer.

### Fuzzing the borrow checker

```sh
sh tests/fuzz.sh                          # .\tests\fuzz.ps1: 500 programs, from seed 1
sh tests/fuzz.sh --count 5000 --seed 77   # more programs, other ones
sh tests/fuzz.sh --show 1234              # the program of the seed 1234
sh tests/fuzz.sh --mutate tests/cases     # changed test programs instead
sh tests/fuzz.sh --sanitize thread        # ThreadSanitizer instead (Linux, macOS)
```

`tests/fuzz` writes small programs that try to get past the borrow checker: a
reference that outlives what it refers to (in a variable, a field, a `ref` field, a
list, a `T?`, a tuple, a closure, a `Cell`, a value of an interface, a generic type,
what a function hands back or keeps), a value used after it was moved, a collection
changed while a loop or a reference looks into it, a `drop` that reads what is gone,
tasks and `invoke for` that reach what their starter frees, `switch by` over a value
that changes, `deep` and `copy`, module-level variables, lifetimes on functions, and
generic code that becomes a view where it is used (`generate.hkl`, `families.hkl`).
With `--mutate` it changes the programs in the files and directories named instead:
a statement left out, moved out of its block, written twice or swapped with the next,
another passing mode, a lifetime left out (`mutate.hkl`).

Every program gets `hklc check`. One that is accepted is built with `--sanitize
address --debug` (or the sanitizer that `--sanitize` names) and run: a report of the
sanitizer, or a crash, is a hole in the checks. `hklc check` that crashes, or an
accepted program that does not build, is a mistake of the compiler. Each finding is
written to `build/fuzz` with the program; the program of a seed is the same on every
machine, so `--show` writes it again. It ends with the number of programs made,
accepted and refused, by family, and what was found, and exits with 1 if it found
anything. On Linux and macOS a program that does not end within a minute is stopped.

A hole that is found is made as small as it gets, fixed in the checker, and becomes a
case in `tests/cases`: a `_errors` program that must be refused, and one that must
still be accepted where the fix could refuse too much.

## Archives for other systems

`dist.sh` (`dist.ps1` on Windows) builds the compiler and the language server for
Windows, Linux and macOS, each for x64 and arm64, and packs each pair into an archive in
`dist/` (`hkl-linux-x64.tar.gz`, `hkl-windows-arm64.zip`, ...). It needs
[zig](https://ziglang.org) besides `build/hklc`: `zig cc` builds for every system from
any one. The programs for Linux carry their C library (musl) and run on every Linux.
`./dist.sh linux` (`.\dist.ps1 -Only linux`) builds only the archives whose name
contains `linux`.

## The language server and the extension

```powershell
.\lsp\build.ps1 -Install
```

builds the server with `build\hklc.exe`, runs its tests, packs the server and the
compiler into a `.vsix` with the extension, and installs that into VS Code. It needs
clang, node and npm, and for `-Install` the `code` command. Run it again whenever the
compiler changes: the server contains the compiler's own front end. See the
[hkl-lsp README](https://github.com/Hyper-Kepler-Language/hkl-lsp).

## Releases

A release is made by pushing a tag `v...` (a tag with a `-`, as in `v1.0.0-rc1`, makes
a pre-release). The workflow `.github/workflows/release.yml` then:

1. takes stage 0 from the release in `stage0`, checked against its SHA-256;
2. builds stage 1, stage 2 and stage 3. Stage 2 and stage 3 must write the same LLVM
   IR: a compiler that builds itself into something different is wrong somewhere;
3. runs `test.sh`;
4. builds the archives with `dist.sh`, and the compiler as LLVM IR for Windows, Linux
   and macOS, each in both forms LLVM writes pointers in (`hkl-llvm-ir.tar.gz`). Any
   machine writes the same bytes for these (`hklc ir --target <system>`);
5. unpacks the archives on Linux x64, Linux arm64 and Windows x64 and runs the tests
   with each; the release waits for these;
6. on Linux x64 and Windows x64, runs the test cases again with AddressSanitizer
   (`test.sh --sanitize address`), on Linux also with ThreadSanitizer, and the fuzzer
   for 400 programs from seed 1 (`tests/fuzz.sh --count 400 --seed 1`); the release
   waits for these as well, since a report there is memory used wrongly by what the
   release would ship;
7. packs the VS Code extension for each system;
8. makes the release with the archives, `SHA256SUMS` and the extensions, and opens a
   pull request that moves `stage0` on to the new release. With `RELEASE_DISPATCH_TOKEN`
   the pull request's checks run as for any other; without it, the release starts
   `nix.yml` on its branch.

Then `.github/workflows/more-systems.yml` tests the release's own archives on Windows
arm64, macOS arm64 and macOS x64, whose runners are often not to be had for a while. A
job there that no runner takes fails only that run, not the release.

hkl-llvm-bootstrap takes in `hkl-llvm-ir.tar.gz`, one tag for each release, and
hkl-lsp publishes the extension to the Marketplace from the same archives.

## Nix

`flake.nix` builds `hklc` and `hkl-lsp` from source, as `bootstrap.sh` does: stage 0
is `hkl-llvm-ir.tar.gz` of the release that `stage0` names, checked against the
SHA-256 that `stage0` lists for it, and clang builds it. The flake reads `stage0`, so
it follows when the pull request after a release moves `stage0` on: a release needs
nothing done to the flake. `nix flake update` takes newer nixpkgs into `flake.lock`.
The submodules `std`, `lsp` and `examples` are inputs of the flake, pinned to the
commits the submodules point at: when one moves, move its input in `flake.nix` to the
same commit and run `nix flake lock`. The workflow `nix.yml` fails when they differ.

```sh
nix develop            # a shell with clang, lld and git: ./bootstrap.sh, ./test.sh
nix build              # result/bin/hklc and result/bin/hkl-lsp
nix flake check        # the package, a few programs built and run, and test.sh
```

`.github/workflows/nix.yml` runs these on Linux, x64 and arm64, when the flake
changes. The flake is for Linux.

## Inside the compiler

What the compiler does with a program, the units it compiles and its cache are
described under "The compiler" in `SPEC.md`. `hklc tokens`, `tree`, `linked`,
`resolved`, `expanded`, `typed`, `borrowed` and `ir` print what each part of it makes.

The first compiler was written in Rust: it first emitted C, then LLVM IR. The compiler
in hkl was ported from it part by part and compared with it on every test program
until both wrote the same LLVM IR, text for text. The Rust compiler is no longer in the
repository; it is in its history.

## Open design questions

- Which variants the built-in `Error` enum has beyond those it has now.
- Whether a task that waits should give its thread to other tasks, for programs with
  very many connections.

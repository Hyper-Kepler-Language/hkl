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
./test.sh                  # Windows: .\test.ps1
./test.sh --accept         # .\test.ps1 -Accept: write what the compiler does now to the .expect files
./test.sh switch           # .\test.ps1 -Only switch: the cases whose name contains "switch"
```

- `tests/cases` holds programs, each a file `name.hkl` or a directory `name` with a
  `main.hkl`, and next to it `name.expect`: what `hklc check` prints for it and, for a
  program that is run, what it prints and how it ends. `tests/runner.hkl` runs all of
  them, several at a time, and runs every program with the leak check on
  (`HKL_LEAK_CHECK=1`). With `--accept` it writes the `.expect` files anew; look at
  the changes with `git diff` before you keep them. A new case gets its `.expect`
  that way.
- The script then checks that the compiler accepts every example in `examples/`, and
  runs `tests/libraries.sh` (`tests/libraries.ps1`): libraries built by `hklc` and used
  from C and from hkl.
- It builds the compiler first if `build/hklc` is not there. After changing the
  compiler, run the bootstrap script, then the tests.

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
   with each; the release waits for these. Windows arm64, macOS arm64 and macOS x64
   are tested the same way, and their results are reported without holding the
   release up;
6. packs the VS Code extension for each system;
7. makes the release with the archives, `SHA256SUMS` and the extensions, and opens a
   pull request that moves `stage0` on to the new release.

hkl-llvm-bootstrap takes in `hkl-llvm-ir.tar.gz`, one tag for each release, and
hkl-lsp publishes the extension to the Marketplace from the same archives.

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
- Versions of packages, and downloading them.
- Whether a task that waits should give its thread to other tasks, for programs with
  very many connections.

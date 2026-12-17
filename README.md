<img src="icon/hkl.svg" alt="hkl" width="96">

# hkl

hkl, the Hyper Kepler Language, is a compiled, statically typed systems programming
language. It feels like C, with the memory model and ideas that made Rust successful.

- **Small and explicit.** No hidden allocation, no exceptions, no implicit copies of
  owning values.
- **Memory safe outside `unsafe`.** The borrow checker follows every reference: no
  use-after-free, no double free, no aliased mutation, and no garbage collector.
- **Keywords over sigils.** Every parameter and every call says how a value is
  passed: `copy`, `deep`, `ref`, `borrow` or `move`.
- **No null, no exceptions.** A value that may be missing is a `T?`, one that may fail
  a `T!E`.

The compiler, `hklc`, is written in hkl and compiles itself. It turns a program into
LLVM IR and has clang build a native program, which needs the C library and nothing
else.

```hkl
import std::io;
import std::list;
import std::string;
import std::text;

int best(ref List<int> scores) {
    mut int top = 0;
    for (int s in ref scores) {
        if s > top { top = copy s; }
    }
    return top;
}

int main() {
    mut List<int> scores = new List<int>();
    str[3] inputs = ["12", " 40", "lots"];
    for (str input in ref inputs) {
        switch by parse_int(trim(ref input)) {
            some n => { (borrow scores).push(copy n); }
            none   => { println(ref format "not a score: {input}"); }
        }
    }
    println(ref format "best of {(ref scores).len()}: {best(ref scores)}");
    return 0;
}
```

```
$ hklc run scores.hkl
not a score: lots
best of 2: 40
```

## Install

- **The compiler.** Each [release](https://github.com/Hyper-Kepler-Language/hkl/releases)
  has an archive for Windows, Linux and macOS, each for x64 and arm64, with `hklc` and
  the language server `hkl-lsp`. Unpack it, put its directory on your `PATH`, and
  install [clang](https://releases.llvm.org/), which `hklc` uses to build programs.
- **Nix.** `nix profile install github:Hyper-Kepler-Language/hkl` builds `hklc` and
  `hkl-lsp` from source, with clang; `nix run github:Hyper-Kepler-Language/hkl -- run hello.hkl`
  runs a program without installing.
- **VS Code.** The extension
  [hkl](https://marketplace.visualstudio.com/items?itemName=HyperKeplerLanguage.hkl)
  brings the compiler and the language server with it: errors as you type,
  highlighting, hover, go to definition, and build, run and debug from the editor.

```
hklc new app                  # make a package in a new directory, with a program that runs
hklc run hello.hkl            # build and run
hklc check hello.hkl          # check without building
hklc check --all-targets hello.hkl   # check for every system and processor hkl knows
hklc expand hello.hkl         # print the program as its annotations build it
hklc build hello.hkl -o hello
hklc test                     # run the tests of the _test.hkl files below this directory
hklc import sqlite3           # add a common package to the hkl.toml of this package
```

## More

- [The website](https://hkl.sh/): a tutorial, the tooling,
  the reference and the standard library.
- [SPEC.md](SPEC.md): the specification of the language.
- [CONTRIBUTING.md](CONTRIBUTING.md): building the compiler, the tests and releases.
- [hkl-stdlib](https://github.com/Hyper-Kepler-Language/hkl-stdlib): the standard
  library (`std/` here).
- [hkl-lsp](https://github.com/Hyper-Kepler-Language/hkl-lsp): the language server and
  the VS Code extension (`lsp/`).
- [examples](https://github.com/Hyper-Kepler-Language/examples): programs from
  `hello.hkl` to a web server (`examples/`).
- [hkl-llvm-bootstrap](https://github.com/Hyper-Kepler-Language/hkl-llvm-bootstrap):
  the compiler of each release as LLVM IR, for building it with clang alone.

hkl is under the [MIT License](LICENSE).

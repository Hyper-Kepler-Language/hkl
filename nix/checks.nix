# What `nix flake check` runs, with the hklc that the flake installs.
#
# - smoke: programs built and run with nothing but the installed hklc on the PATH (no
#   clang in the build environment), a `--release` build (ThinLTO with ld.lld on
#   Linux), and on Linux a check that the programs use the dynamic loader of Nix, so
#   that they run on NixOS.
# - tests: test.sh, the whole suite (the cases, the examples, the files of std, the
#   libraries, bind, packages and the cache), with the installed hklc as build/hklc.
{
  lib,
  stdenv,
  runCommand,
  hkl,
  src,
  llvmPackages,
  git,
  patchelf,
}:

let
  hello = builtins.toFile "hello.hkl" ''
    import std::io;

    int main() {
        println("hello from nix");
        return 0;
    }
  '';
in
{
  smoke =
    runCommand "hkl-smoke"
      {
        nativeBuildInputs = [ hkl ] ++ lib.optional stdenv.hostPlatform.isLinux patchelf;
      }
      ''
        export HOME=$TMPDIR HKL_CACHE=$TMPDIR/hkl-cache
        cd $TMPDIR
        cp ${hello} hello.hkl
        cp ${src}/examples/std/wordcount.hkl wordcount.hkl

        [ "$(hklc run hello.hkl)" = "hello from nix" ]

        hklc build wordcount.hkl -o wordcount
        echo "one two two" > words.txt
        ./wordcount words.txt > counted
        grep -qx "two: 2" counted

        hklc build wordcount.hkl -o wordcount-release --release
        ./wordcount-release words.txt > counted-release
        cmp counted counted-release

        ${lib.optionalString stdenv.hostPlatform.isLinux ''
          for program in wordcount wordcount-release; do
            loader=$(patchelf --print-interpreter $program)
            echo "$program: $loader"
            case "$loader" in
              ${builtins.storeDir}/*) ;;
              *) echo "$program does not use the dynamic loader of Nix" >&2; exit 1 ;;
            esac
          done
        ''}

        touch $out
      '';

  tests = stdenv.mkDerivation {
    name = "hkl-tests";
    inherit src;
    nativeBuildInputs = [
      hkl
      llvmPackages.clang
      git
    ];
    dontConfigure = true;
    dontInstall = true;
    # The flags the clang of Nix adds for hardening (`-fPIC` among them) are for
    # Linux: bind's tests also run clang for Windows (`--target x86_64-windows-msvc`),
    # which refuses them.
    hardeningDisable = [ "all" ];
    buildPhase = ''
      runHook preBuild
      export HOME=$TMPDIR HKL_CACHE=$TMPDIR/hkl-cache
      # The clang of Nix is a script that hands its arguments on in a file, quoted by
      # bash: without a UTF-8 locale a path that is not ASCII (tests/paths.sh) is
      # written with escapes there, which clang does not read.
      export LC_ALL=C.UTF-8
      patchShebangs test.sh tests
      mkdir -p build
      ln -s ${hkl}/bin/hklc build/hklc
      ./test.sh
      touch $out
      runHook postBuild
    '';
  };
}

# hkl from source: the compiler `hklc` and the language server `hkl-lsp`.
#
# The compiler is written in hkl. Stage 0 is the compiler of the release that the
# file `stage0` names, as LLVM IR (`hkl-llvm-ir.tar.gz` of that release, checked
# against the SHA-256 that `stage0` lists for it); clang builds it. It builds the
# compiler from src/ (stage 1), which builds itself (stage 2, the `hklc` installed).
# Nothing else is downloaded: the standard library, the language server and the
# examples are the submodules of the flake.
{
  lib,
  stdenv,
  llvmPackages,
  makeWrapper,
  src,
  version,
  stage0,
  stage0Tag,
}:

let
  clang = llvmPackages.clang;
  # `ld.lld` wrapped by nixpkgs, so that what it links finds its libraries and its
  # dynamic loader on NixOS. hklc links with it for ThinLTO in `--release` builds.
  # macOS builds use the linker of macOS for that.
  lld = llvmPackages.bintools;
  ir = if stdenv.hostPlatform.isDarwin then "hklc-macos.ll" else "hklc-linux.ll";
in
stdenv.mkDerivation {
  pname = "hkl";
  inherit version src;

  nativeBuildInputs = [
    clang
    makeWrapper
  ];

  # hklc starts clang by name, and the build uses the clang above.
  env.HKL_CC = "clang";

  configurePhase = ''
    runHook preConfigure
    export HKL_CACHE=$TMPDIR/hkl-cache
    # bootstrap.sh builds stage 0 from bootstrap/ when it holds the release that
    # `stage0` names, and downloads nothing then.
    rm -rf bootstrap
    mkdir bootstrap
    tar -xzf ${stage0} -C bootstrap ./${ir}
    echo ${stage0Tag} > bootstrap/VERSION
    patchShebangs bootstrap.sh
    runHook postConfigure
  '';

  buildPhase = ''
    runHook preBuild
    ./bootstrap.sh
    build/hklc build lsp/server/main.hkl -o build/hkl-lsp
    runHook postBuild
  '';

  installPhase = ''
    runHook preInstall
    install -Dm755 build/hklc $out/bin/hklc
    install -Dm755 build/hkl-lsp $out/bin/hkl-lsp
    install -Dm644 SPEC.md $out/share/doc/hkl/SPEC.md
    install -Dm644 LICENSE $out/share/licenses/hkl/LICENSE

    # hklc hands the code it generates to clang when it builds a program. It finds
    # these first on the PATH: clang, llvm-ar beside it for static libraries, and
    # on Linux ld.lld for `--release`. `HKL_CC` still names another compiler.
    tools=$out/libexec/hkl
    mkdir -p $tools
    ln -s ${clang}/bin/clang $tools/clang
    ln -s ${llvmPackages.llvm}/bin/llvm-ar $tools/llvm-ar
  ''
  + lib.optionalString stdenv.hostPlatform.isLinux ''
    test -x ${lld}/bin/ld.lld
    ln -s ${lld}/bin/ld.lld $tools/ld.lld
  ''
  + ''
    wrapProgram $out/bin/hklc --prefix PATH : $tools
    runHook postInstall
  '';

  # The stage 0 IR is only needed to build; what is installed must not refer to it.
  disallowedReferences = [ stage0 ];

  meta = {
    description = "Compiler and language server of hkl, a systems programming language";
    homepage = "https://hyper-kepler-language.github.io/";
    license = lib.licenses.mit;
    mainProgram = "hklc";
    platforms = [
      "x86_64-linux"
      "aarch64-linux"
      "x86_64-darwin"
      "aarch64-darwin"
    ];
  };
}

{
  description = "hkl, a systems programming language: the compiler hklc and the language server hkl-lsp";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-26.11";

    # The submodules std, lsp and examples, at the commits this repository's
    # submodules point at (`git ls-tree HEAD std lsp examples`); the workflow nix.yml
    # checks that they agree. When a submodule moves, its commit here moves with it.
    # (bootstrap is not needed: stage 0 comes from the release that `stage0` names.)
    std = {
      url = "github:Hyper-Kepler-Language/hkl-stdlib/a0c7e24cff562aa4cdc17726e1a8e578c0a98c4e";
      flake = false;
    };
    lsp = {
      url = "github:Hyper-Kepler-Language/hkl-lsp/340ed272a09a2ae50c76f6c0d45db877d6913866";
      flake = false;
    };
    examples = {
      url = "github:Hyper-Kepler-Language/examples/2fd09bbdf49b06da2fe7ac6f4f6fc9427e2e06ff";
      flake = false;
    };
  };

  outputs =
    {
      self,
      nixpkgs,
      std,
      lsp,
      examples,
    }:
    let
      inherit (nixpkgs) lib;

      # The flake is for Linux.
      systems = [
        "x86_64-linux"
        "aarch64-linux"
      ];

      pkgsFor = system: nixpkgs.legacyPackages.${system};

      forAllSystems = f: lib.genAttrs systems (system: f (pkgsFor system));

      # Stage 0 is the compiler of the release that `stage0` names, as LLVM IR: the
      # release's hkl-llvm-ir.tar.gz, with the SHA-256 that `stage0` lists for it.
      # When a release moves `stage0` on, the flake follows it.
      stage0Lines = lib.splitString "\n" (lib.replaceStrings [ "\r" ] [ "" ] (builtins.readFile ./stage0));
      stage0Tag = lib.trim (builtins.head stage0Lines);
      stage0Sum =
        let
          line = lib.findFirst (
            line: lib.hasSuffix " hkl-llvm-ir.tar.gz" line
          ) (throw "stage0 lists no SHA-256 for hkl-llvm-ir.tar.gz") stage0Lines;
        in
        builtins.head (lib.splitString " " line);

      # The repository without its submodules, and the three inputs in their places.
      own = lib.fileset.toSource {
        root = ./.;
        fileset = lib.fileset.difference ./. (
          lib.fileset.unions [
            (lib.fileset.maybeMissing ./.github)
            (lib.fileset.maybeMissing ./bootstrap)
            (lib.fileset.maybeMissing ./std)
            (lib.fileset.maybeMissing ./lsp)
            (lib.fileset.maybeMissing ./examples)
            ./flake.nix
            (lib.fileset.maybeMissing ./flake.lock)
            ./nix
            ./README.md
            ./CONTRIBUTING.md
          ]
        );
      };
      srcFor =
        pkgs:
        pkgs.runCommand "hkl-source" { } ''
          cp -r ${own} $out
          chmod -R u+w $out
          cp -r ${std} $out/std
          cp -r ${lsp} $out/lsp
          cp -r ${examples} $out/examples
          chmod -R u+w $out/std $out/lsp $out/examples
        '';

      # The flake builds the newest commit, not a release.
      version =
        let
          date = self.lastModifiedDate or "19700101";
        in
        "0-unstable-${builtins.substring 0 4 date}-${builtins.substring 4 2 date}-${builtins.substring 6 2 date}";
    in
    {
      packages = forAllSystems (
        pkgs:
        let
          stage0 = pkgs.fetchurl {
            name = "hkl-llvm-ir-${stage0Tag}.tar.gz";
            url = "https://github.com/Hyper-Kepler-Language/hkl/releases/download/${stage0Tag}/hkl-llvm-ir.tar.gz";
            sha256 = stage0Sum;
          };
          hkl = pkgs.callPackage ./nix/package.nix {
            src = srcFor pkgs;
            inherit
              version
              stage0
              stage0Tag
              ;
          };
        in
        {
          inherit hkl;
          default = hkl;
        }
      );

      apps = forAllSystems (pkgs: {
        default = {
          type = "app";
          program = lib.getExe self.packages.${pkgs.stdenv.hostPlatform.system}.hkl;
          meta.description = "hklc, the compiler of hkl";
        };
      });

      checks = forAllSystems (
        pkgs:
        let
          hkl = self.packages.${pkgs.stdenv.hostPlatform.system}.hkl;
        in
        {
          package = hkl;
        }
        // removeAttrs (pkgs.callPackage ./nix/checks.nix { inherit hkl; src = srcFor pkgs; }) [
          "override"
          "overrideDerivation"
        ]
      );

      # For working on hkl: clang for the compiler and the programs it builds, lld
      # (ld.lld) for `--release` on Linux, git for the submodules and
      # tests/packages.sh. `./bootstrap.sh` and `./test.sh` then work as described in
      # CONTRIBUTING.md.
      devShells = forAllSystems (pkgs: {
        default = pkgs.mkShell {
          packages = [
            pkgs.llvmPackages.clang
            pkgs.git
          ]
          ++ lib.optional pkgs.stdenv.hostPlatform.isLinux pkgs.llvmPackages.bintools;
        };
      });

      formatter = forAllSystems (pkgs: pkgs.nixfmt);
    };
}

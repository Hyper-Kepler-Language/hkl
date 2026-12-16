{
  description = "hkl, a systems programming language: the compiler hklc and the language server hkl-lsp";

  inputs = {
    # The standard library, the language server and the examples are submodules, and
    # the build needs them. Nix 2.27 or later fetches them with the flake.
    self.submodules = true;

    nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-26.11";
    # Nixpkgs 26.11 builds nothing for x86_64-darwin any more; 26.05 is its last.
    nixpkgs-x86_64-darwin.url = "github:NixOS/nixpkgs/nixpkgs-26.05-darwin";
  };

  outputs =
    {
      self,
      nixpkgs,
      nixpkgs-x86_64-darwin,
    }:
    let
      inherit (nixpkgs) lib;

      systems = [
        "x86_64-linux"
        "aarch64-linux"
        "x86_64-darwin"
        "aarch64-darwin"
      ];

      pkgsFor =
        system:
        if system == "x86_64-darwin" then
          import nixpkgs-x86_64-darwin {
            inherit system;
            config.allowDeprecatedx86_64Darwin = true;
          }
        else
          nixpkgs.legacyPackages.${system};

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

      # The build needs the submodules. Without them (Nix before 2.27, which ignores
      # `self.submodules`) it stops here and says so.
      src =
        assert lib.assertMsg (builtins.pathExists ./std/builtin.hkl) ''
          The submodules std, lsp and examples of hkl are missing from the flake's source.
          They are fetched with the flake by Nix 2.27 or later (`inputs.self.submodules`).
        '';
        lib.fileset.toSource {
          root = ./.;
          fileset = lib.fileset.difference ./. (
            lib.fileset.unions [
              (lib.fileset.maybeMissing ./.github)
              (lib.fileset.maybeMissing ./bootstrap)
              ./flake.nix
              (lib.fileset.maybeMissing ./flake.lock)
              ./nix
              ./README.md
              ./CONTRIBUTING.md
            ]
          );
        };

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
            inherit
              src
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
        // removeAttrs (pkgs.callPackage ./nix/checks.nix { inherit hkl src; }) [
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

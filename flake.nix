{
  description = "gomoku";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixpkgs-unstable";
    nixgl = {
      url = "github:nix-community/nixGL";
      inputs.nixpkgs.follows = "nixpkgs";
    };
  };

  outputs =
    { self, nixpkgs, nixgl }@inputs:
    let
      inherit (self) outputs;

      forAllSystems =
        function:
        nixpkgs.lib.genAttrs nixpkgs.lib.systems.flakeExposed (
          system: function (import nixpkgs {
            inherit system;
            overlays = [ nixgl.overlay ];
          })
        );
    in
    {
      formatter = forAllSystems (pkgs: pkgs.nixfmt);
      devShells = forAllSystems (pkgs: {
        default =
          let
            stdenv = pkgs.stdenvAdapters.useMoldLinker pkgs.llvmPackages_23.stdenv;
          in
          (pkgs.mkShell.override { inherit stdenv; }) rec {
            nativeBuildInputs = with pkgs; [
              nasm
              valgrind
              gdb

              pkgs.nixgl.auto.nixGLDefault

              wayland
              wayland-protocols
              wayland-scanner
              libxkbcommon
              libGL
              mesa
              
              libX11
              libX11.dev
              libXcursor
              libXi
              libXinerama
              libXrandr

              alsa-lib

              clang-tools
              bear
            ];

            shellHook = ''
              unset NIX_ENFORCE_NO_NATIVE
            '';
            LD_LIBRARY_PATH = pkgs.lib.makeLibraryPath nativeBuildInputs;
          };
      });
    };
}

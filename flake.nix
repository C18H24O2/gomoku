{
  description = "gomoku";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixpkgs-unstable";
  };

  outputs =
    { self, nixpkgs, ... }@inputs:
    let
      inherit (self) outputs;

      forAllSystems =
        function:
        nixpkgs.lib.genAttrs nixpkgs.lib.systems.flakeExposed (
          system: function nixpkgs.legacyPackages.${system}
        );
    in
    {
      formatter = forAllSystems (pkgs: pkgs.nixfmt);
      devShells = forAllSystems (pkgs: {
        default =
          let
            stdenv = pkgs.stdenvAdapters.useMoldLinker pkgs.llvmPackages_23.stdenv;
          in
          (pkgs.mkShell.override { inherit stdenv; }) {
            nativeBuildInputs = with pkgs; [
              nasm
              valgrind
              gdb
              clang-tools
              bear
            ];
          };
      });
    };
}

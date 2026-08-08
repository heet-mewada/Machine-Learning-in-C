{
  description = "Zigine- 2D game engine";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-26.05";
  };

  outputs =
    { self, nixpkgs }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs {
        inherit system;
        config.allowUnfree = true;
      };
    in
    {
      devShells.${system} = {
        default = pkgs.mkShell {
          buildInputs = [
            pkgs.clang-tools
            pkgs.clang
            pkgs.llvm

            pkgs.pkg-config
            pkgs.tree
            pkgs.onefetch
          ];
          shellHook = ''
            onefetch
            exec zsh
          '';
        };

      };
    };
}

{
  description = "CTF task";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixpkgs-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs =
    {
      nixpkgs,
      flake-utils,
      ...
    }:
    flake-utils.lib.eachDefaultSystem (
      system:
      let
        pkgs = import nixpkgs { inherit system; };
        deps = with pkgs; [
          glibc
          openssl
        ];
      in
      {
        devShells = {
          default = pkgs.mkShell {
            packages =
              with pkgs;
              [
                zsh
                pkg-config
                clang
                lld
                clang-tools
              ]
              ++ deps;
          };
        };
        packages = {
          default = pkgs.clangStdenv.mkDerivation (finalAttrs: {
            pname = "hack_me";
            version = "0.1.0";

            src = ./.;

            nativeBuildInputs = with pkgs; [
              pkg-config
              clang
              lld
            ];

            buildInputs = deps;

            installPhase = ''
              runHook preInstall
              mkdir -p $out/bin
              cp build/hack_me $out/bin/
              runHook postInstall
            '';
          });
        };
      }
    );

}

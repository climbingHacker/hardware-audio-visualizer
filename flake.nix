{
  description = "PlatformIO with VSCodium";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs =
    { nixpkgs, ... }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs {
        inherit system;
        overlays = [
          (final: prev: {
            pythonPackagesExtensions = prev.pythonPackagesExtensions ++ [
              (python-final: python-prev: {
                marshmallow = python-prev.marshmallow.overridePythonAttrs (old: {
                  postPatch = (old.postPatch or "") + ''
                    substituteInPlace pyproject.toml \
                      --replace-fail "flit_core<4" "flit_core"
                  '';
                });
              })
            ];
          })
        ];
      };
    in
    {
      devShells.${system}.default = pkgs.mkShell {
        packages = with pkgs; [
          vscodium
          platformio
          python313
          git
          curl
          unzip
          zip
          gnumake
          gcc
          gdb
          libusb1
          openssl
          zlib
          ncurses
        ];

        shellHook = ''
          export PLATFORMIO_CORE_DIR="$PWD/.platformio"
        '';
      };
    };
}

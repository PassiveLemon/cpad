{
  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixpkgs-unstable";

    flake-parts = {
      url = "github:hercules-ci/flake-parts";
      inputs.nixpkgs-lib.follows = "nixpkgs";
    };
  };

  outputs = { ... } @ inputs:
  inputs.flake-parts.lib.mkFlake { inherit inputs; } {
    systems = [ "x86_64-linux" ];

    perSystem = { self', system, ... }:
    let
      pkgs = import inputs.nixpkgs { inherit system; };
      lib = pkgs.lib;

      targetPkgsDefault = with pkgs; [
        gcc gnumake bear
        libevdev cjson
        arduino-cli
      ];

      rootCheck = "test -e ./flake.nix || (echo 'Run from root of repository' ; exit 1)";

      arduino-sketch = "nimpad";
      arduino-config = "--config-file ./arduino-cli.yaml";
      arduino-fqbn = "--fqbn arduino:avr:micro";
      arduino-port = "--port /dev/serial/by-id/usb-Arduino_LLC_Arduino_Micro-if00";
    in
    {
      devShells = {
        default = pkgs.mkShell {
          packages = targetPkgsDefault;
          shellHook = ''
            set -e
            ${rootCheck}
            alias arduino-cli="arduino-cli ${arduino-config}"
            alias editor="lite-xl $PWD &"
            alias nr="nix run"
          '';
        };
      };
      packages = {
        default = self'.packages.nimpad;
        nimpad = pkgs.callPackage ./package.nix { };
        bear = pkgs.writeShellApplication {
          name = "upload";
          runtimeInputs = targetPkgsDefault;
          text = ''
            ${rootCheck}
            bear -- make nimpad
          '';
        };
        upload = pkgs.writeShellApplication {
          name = "upload";
          runtimeInputs = with pkgs; [ arduino-cli ];
          text = ''
            ${rootCheck}
            ${lib.getExe self'.packages.build};
            arduino-cli compile ${arduino-sketch} ${arduino-config} ${arduino-fqbn}
            arduino-cli upload ${arduino-sketch} ${arduino-config} ${arduino-fqbn} ${arduino-port}
          '';
        };
      };
    };
  };
}


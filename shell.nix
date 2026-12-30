let
  pkgs = import (fetchTarball "https://github.com/NixOS/nixpkgs/archive/nixos-26.11.tar.gz") { };
in
pkgs.mkShell {
  packages = with pkgs; [ clang-tools cmake ninja gdb ];
  hardeningDisable = [ "fortify" ];
}
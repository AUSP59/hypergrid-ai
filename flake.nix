{
  description = "HyperGrid-AI dev shell";
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-24.05";
  outputs = { self, nixpkgs }:
  let pkgs = import nixpkgs { system = "x86_64-linux"; };
  in {
    devShells.x86_64-linux.default = pkgs.mkShell {
      packages = with pkgs; [ cmake ninja gcc clang llvmPackages.llvm clang-tools git python3 ccache pkg-config valgrind ];
      shellHook = ''
        export CC=${pkgs.clang}/bin/clang
        export CXX=${pkgs.clang}/bin/clang++
        export CCACHE_DIR=.ccache
      '';
    };
  };
}

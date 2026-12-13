{ pkgs ? import <nixpkgs> {} }:
pkgs.mkShell {
  nativeBuildInputs = with pkgs; [ cmake pkg-config gcc ];
  buildInputs = with pkgs; [ glfw glew glm libGL ];
}

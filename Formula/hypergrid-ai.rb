class HypergridAi < Formula
  desc "Verifiable path planning primitives"
  homepage "https://github.com/AUSP59/HyperGrid-AI"
  url "https://github.com/AUSP59/HyperGrid-AI/archive/refs/tags/v0.1.0.tar.gz"
  sha256 "REPLACE_ME_WITH_REAL_TARBALL_SHA256"
  license "MIT"

  depends_on "cmake" => :build
  depends_on "ninja" => :build

  def install
    system "cmake", "-S", ".", "-B", "build", "-G", "Ninja", *std_cmake_args
    system "cmake", "--build", "build", "-j"
    system "cmake", "--install", "build"
  end

  test do
    system "#{bin}/hypergrid_cli", "--help"
  end
end

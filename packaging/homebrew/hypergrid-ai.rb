class HypergridAi < Formula
  desc "Verifiable path planning primitives"
  homepage "https://github.com/AUSP59/HyperGrid-AI"
  url "REPLACE_WITH_TARBALL_URL"
  sha256 "REPLACE_WITH_SHA256"
  license "MIT"

  depends_on "cmake" => :build
  depends_on "ninja" => :build

  def install
    system "cmake", "-S", ".", "-B", "build", "-G", "Ninja", *std_cmake_args
    system "cmake", "--build", "build", "-j"
    system "cmake", "--install", "build"
  end

  test do
    system "#{bin}/hypergrid_cli", "--help" if File.exist?("#{bin}/hypergrid_cli")
  end
end

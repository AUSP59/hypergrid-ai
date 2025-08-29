class HypergridAi < Formula
  desc "Fast, verifiable hex-grid AI engine (C++20)"
  homepage "https://example.org/hypergrid-ai"
  url "https://example.org/releases/hypergrid-ai-0.2.0.tar.gz"
  sha256 "CHANGE_ME"
  license "Apache-2.0"
  depends_on "cmake" => :build
  depends_on "ninja" => :build
  def install
    system "cmake", "-S", ".", "-B", "build", "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release"
    system "cmake", "--build", "build"
    system "cmake", "--install", "build", "--prefix", prefix
  end
  test do
    system "#{bin}/hypergrid-cli", "--version"
  end
end

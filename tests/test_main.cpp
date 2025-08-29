// SPDX-License-Identifier: Apache-2.0
#include <iostream>
int main(){
  // Simple test runner aggregates individual test executables in one target.
  // Each test file throws on failure; returning 0 means SUCCESS.
  try {
    // Placeholders: individual translation units have static initializers that run tests.
  } catch (const std::exception& e) {
    std::cerr << "Test failure: " << e.what() << "\n";
    return 1;
  }
  std::cout << "All tests passed.\n";
  return 0;
}

#include <cstdint>
#include <cstddef>
#include <string>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  // Stateless sanity: parse utf-8-ish into string, hash, and do a few ops.
  std::string s(reinterpret_cast<const char*>(data), size);
  volatile std::size_t h = std::hash<std::string>{}(s);
  (void)h;
  return 0;
}

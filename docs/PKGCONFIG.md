# pkg-config Support

Use `pkgconfig/hypergrid.pc.in` and in your CMake add:

```cmake
configure_file(pkgconfig/hypergrid.pc.in ${CMAKE_BINARY_DIR}/hypergrid.pc @ONLY)
install(FILES ${CMAKE_BINARY_DIR}/hypergrid.pc DESTINATION lib/pkgconfig)
```

vcpkg_from_git(
    OUT_SOURCE_PATH SOURCE_PATH
    URL https://github.com/AUSP59/HyperGrid-AI.git
    REF v0.1.0
)
vcpkg_cmake_configure(SOURCE_PATH ${SOURCE_PATH})
vcpkg_cmake_build(TARGETS hypergrid)
vcpkg_cmake_install()
vcpkg_cmake_config_fixup(PACKAGE_NAME hypergrid-ai CONFIG_PATH lib/cmake/HyperGridAI)
file(WRITE ${CURRENT_PACKAGES_DIR}/share/hypergrid-ai/copyright "MIT License; see LICENSE")

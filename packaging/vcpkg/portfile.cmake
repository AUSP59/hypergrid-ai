vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO AUSP59/HyperGrid-AI
    REF v0.1.0
    SHA512 0
)
vcpkg_cmake_configure(SOURCE_PATH ${SOURCE_PATH})
vcpkg_cmake_build()
vcpkg_cmake_install()
vcpkg_cmake_config_fixup(CONFIG_PATH lib/cmake)
file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/include")

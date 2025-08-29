include(CMakePackageConfigHelpers)
set(TARGETS_EXPORT_NAME HyperGridAITargets)
set(CONFIG_INSTALL_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/HyperGridAI)

install(EXPORT ${TARGETS_EXPORT_NAME}
  NAMESPACE HyperGridAI::
  DESTINATION ${CONFIG_INSTALL_DIR})

configure_package_config_file(
  ${CMAKE_CURRENT_LIST_DIR}/HyperGridAIConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/HyperGridAIConfig.cmake
  INSTALL_DESTINATION ${CONFIG_INSTALL_DIR}
)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/HyperGridAIConfigVersion.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)

install(FILES
  ${CMAKE_CURRENT_BINARY_DIR}/HyperGridAIConfig.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/HyperGridAIConfigVersion.cmake
  DESTINATION ${CONFIG_INSTALL_DIR}
)

# pkg-config
configure_file(${CMAKE_CURRENT_LIST_DIR}/hypergridai.pc.in
               ${CMAKE_CURRENT_BINARY_DIR}/hypergridai.pc @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/hypergridai.pc
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

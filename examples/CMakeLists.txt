file(GLOB example_py_files "*.py")
install(PROGRAMS
  ${example_py_files}
  DESTINATION ${CMAKE_INSTALL_PREFIX}/bin
)

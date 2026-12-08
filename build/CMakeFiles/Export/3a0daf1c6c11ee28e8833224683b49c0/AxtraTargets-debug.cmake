#----------------------------------------------------------------
# Generated CMake target import file for configuration "Debug".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "AXTRA::glad" for configuration "Debug"
set_property(TARGET AXTRA::glad APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(AXTRA::glad PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_DEBUG "C"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/lib/libglad.a"
  )

list(APPEND _cmake_import_check_targets AXTRA::glad )
list(APPEND _cmake_import_check_files_for_AXTRA::glad "${_IMPORT_PREFIX}/lib/libglad.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)

# FindNode.cmake - Locate Node.js development files
# This module defines the following variables:
#   Node_INCLUDE_DIRS - Include directories for Node.js
#   Node_LIBRARIES    - Libraries for Node.js

find_package(PkgConfig QUIET)
if(PKG_CONFIG_FOUND)
    pkg_check_modules(NODE QUIET node)
endif()

if(NODE_FOUND)
    set(Node_INCLUDE_DIRS ${NODE_INCLUDE_DIRS})
    set(Node_LIBRARIES ${NODE_LIBRARIES})
else()
    # Manual fallback if pkg-config fails
    find_path(Node_INCLUDE_DIR NAMES node.h PATHS /usr/include /usr/include/node /usr/local/include)
    find_library(Node_LIBRARY NAMES node libnode PATHS /usr/lib /usr/local/lib /usr/lib/x86_64-linux-gnu)

    if(Node_INCLUDE_DIR AND Node_LIBRARY)
        set(Node_INCLUDE_DIRS ${Node_INCLUDE_DIR})
        set(Node_LIBRARIES ${Node_LIBRARY})
    else()
        message(FATAL_ERROR "Could not find Node.js development files. Install libnode-dev or specify paths manually.")
    endif()
endif()

mark_as_advanced(Node_INCLUDE_DIRS Node_LIBRARIES)

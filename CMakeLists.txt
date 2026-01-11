cmake_minimum_required(VERSION 3.10)
project(v8_demo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

find_package(Node REQUIRED)
find_package(UV REQUIRED)

# ===============================================================

add_executable(v8_demo src/v8_demo.cpp)
target_include_directories(v8_demo PRIVATE ${Node_INCLUDE_DIRS})
target_link_libraries(v8_demo PRIVATE ${Node_LIBRARIES})

# ===============================================================

add_executable(uv_demo src/uv_demo.cpp)

target_include_directories(uv_demo PRIVATE ${LIBUV_INCLUDE_DIRS})
target_link_libraries(uv_demo PRIVATE ${LIBUV_LIBRARIES})

# ===============================================================

add_executable(simple_node src/simple_node.cpp)

target_include_directories(simple_node PRIVATE ${Node_INCLUDE_DIRS} ${LIBUV_INCLUDE_DIRS})
target_link_libraries(simple_node PRIVATE ${Node_LIBRARIES} ${LIBUV_LIBRARIES})

# ===============================================================

add_executable(embed_node src/embed_node.cpp)

target_include_directories(embed_node PRIVATE ${Node_INCLUDE_DIRS}  ${LIBUV_INCLUDE_DIRS})
target_link_libraries(embed_node PRIVATE ${Node_LIBRARIES} ${LIBUV_LIBRARIES})

cmake_minimum_required(VERSION 3.10)
project(SnakeGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Thêm đường dẫn tới header
include_directories(include)

# Lấy tất cả file .cpp trong thư mục src/
file(GLOB SOURCES src/*.cpp)

# Tạo file thực thi
add_executable(SnakeGame ${SOURCES})

# Cấu hình SFML
set(SFML_DIR "C:/SFML-2.6.1/lib/cmake/SFML")
find_package(SFML 2.5 COMPONENTS graphics audio window system REQUIRED)
target_link_libraries(SnakeGame sfml-graphics sfml-audio sfml-window sfml-system)

# ✅ Tự động copy thư mục assets vào thư mục build sau khi build xong
add_custom_command(TARGET SnakeGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        ${CMAKE_BINARY_DIR}/assets
)

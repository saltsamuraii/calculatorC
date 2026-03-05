cmake_minimum_required(VERSION 3.15)
project(calculatorC C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Где стоит raylib через brew
set(RAYLIB_ROOT "/opt/homebrew/opt/raylib")

add_executable(calculatorC
        main.c
)

# Подключаем заголовки и либы raylib
target_include_directories(calculatorC PRIVATE "${RAYLIB_ROOT}/include")
target_link_directories(calculatorC PRIVATE "${RAYLIB_ROOT}/lib")
target_link_libraries(calculatorC PRIVATE raylib)

# Для macOS нужны фреймворки
if(APPLE)
    target_link_libraries(calculatorC PRIVATE
            "-framework IOKit"
            "-framework Cocoa"
            "-framework OpenGL"
    )
endif()
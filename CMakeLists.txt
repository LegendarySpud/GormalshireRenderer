cmake_minimum_required(VERSION 3.16)

project(main LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/glad.c
)

# Headers
target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Dependencies
find_package(glfw3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

if(APPLE)
    target_link_libraries(${PROJECT_NAME}
        PRIVATE
            glfw
            "-framework OpenGL"
    )
else()
    target_link_libraries(${PROJECT_NAME}
        PRIVATE
            glfw
            OpenGL::GL
    )
endif()

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
endif()

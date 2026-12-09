cmake_minimum_required(VERSION 3.16)
project(milktea CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_executable(milktea ${SOURCES})
target_include_directories(milktea PRIVATE include)

if(MSVC)
    # 源码是 UTF-8，MSVC 必须显式加 /utf-8，否则中文菜单是乱码
    target_compile_options(milktea PRIVATE /utf-8 /W3)
    # F5 运行时工作目录设成仓库根目录，程序才能按相对路径找到 data/products.txt
    set_target_properties(milktea PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")
else()
    target_compile_options(milktea PRIVATE -Wall -Wextra)
endif()

# 数据和测试文件拷到 exe 旁边，直接双击运行也能读到
foreach(dir data tests)
    if(EXISTS "${CMAKE_SOURCE_DIR}/${dir}")
        add_custom_command(TARGET milktea POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                    "${CMAKE_SOURCE_DIR}/${dir}" "$<TARGET_FILE_DIR:milktea>/${dir}")
    endif()
endforeach()

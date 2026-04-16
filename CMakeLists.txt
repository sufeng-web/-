cmake_minimum_required(VERSION 3.10)
if(MSVC)
    add_compile_options(/utf-8)
endif()
#3查找QT库
SET(CMAKE_TOOLCHAIN_FILE  "${CMAKE_CURRENT_SOURCE_DIR}/../thirdparty_install/vcpkg/scripts/buildsystems/vcpkg.cmake"  CACHE STRING  "Vcpkg toolchain file")
project(networkDebuggingAssistant CXX)

# 1. 设置 C++ 标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 2. 开启 Qt 的三大自动生成工具 (这是新手写 CMake 最容易漏掉的坑！)
set(CMAKE_AUTOMOC ON) # 自动处理包含 Q_OBJECT 的宏，生成 moc 文件
set(CMAKE_AUTORCC ON) # 自动处理 Qt 资源文件 (.qrc)
set(CMAKE_AUTOUIC ON) # 自动编译 Qt Designer 生成的界面文件 (.ui)

find_package(Qt5 COMPONENTS Widgets SerialPort Network REQUIRED)
#4 定义源码列表
set( SOURCES 
       src/main.cpp
	   src/networkWidget.cpp
	   src/networkWidget.h
       src/model/NetworkModel.h
       src/model/NetworkModel.cpp
       src/control/NetworkController.h
       src/control/NetworkController.cpp
	   src/widget.cpp
	   src/widget.h
)

#5.添加可执行文件
add_executable(NDA ${SOURCES})
#6 qt库连接到程序上
target_link_libraries(NDA PRIVATE
	Qt5::Widgets
	Qt5::SerialPort
	Qt5::Network
)

#7 .编译输出路劲
set_target_properties(NDA PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

message(STATUS "Debug Pratice:use Debug config and set breakpoints to practice.")
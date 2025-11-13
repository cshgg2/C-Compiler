cmake_minimum_required(VERSION 3.18)

project(llvm_expr)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 99)

### LLVM_DIR=
find_package(LLVM REQUIRED CONFIG) ###这行执行成功后会找到以LLVM开头的属性
list(APPEND CMAKE_MODULE_PATH "${LLVM_CMAKE_DIR}")

### 导入LLVM的一些变量和函数
include(AddLLVM)
include_directories("${LLVM_BINARY_DIR}/include" "${LLVM_INCLUDE_DIRS}")
add_definitions(${LLVM_DEFINITIONS})

if(NOT ${LLVM_ENABLE_RTTI})
    #For non_MSVC compilers
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-rtti")
endif() 

#设置内部变量，以及一些链接
set(LLVM_LINK_COMPONENTS
    Core      ### 提供LLVM IR的核心类
    Support   ### 提供一些数据结构
)

add_llvm_executable(${PROJECT_NAME} main.cc lexer.cc parser.cc printVisitor.cc codegen.cc)

set(EXECUTABLE_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/bin)







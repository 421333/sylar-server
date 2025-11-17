cmake_minimum_required(VERSION 3.16)

project(wcong)

# 生成 compile_commands.json 用于语言服务器
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# CMAKE_VERBOSE_MAKEFILE的作用是让make在执行时显示详细信息
# 这样可以帮助我们调试CMake文件，了解编译和链接的具体
set(CMAKE_VERBOSE_MAKEFILE ON)

# 设置C++编译选项
# $ENV{CXXFLAGS}: 这个变量允许我们从环境变量中继承编译选项
# -rdynamic: 这个选项告诉链接器将所有符号添加到动态符号表中
# -std=c++11: 使用C++11标准进行编译
# -Wall: 启用所有警告信息
# -Wextra: 启用额外的警告信息
# -Werror: 将所有警告视为错误
# -Wno-unused: 禁用未使用变量的警告
# -Wno-deprecated-declarations: 禁用弃用声明的警告
# -g: 生成调试信息
# -O3: 启用高级别的优化
set(CMAKE_CXX_FLAGS "$ENV{CXXFLAGS} -rdynamic -std=c++11 -Wall -Wextra -Werror -Wno-unused -Wno-deprecated-declarations -g -O0")

# 1. 引入 FetchContent 模块
include(FetchContent)

# 2. 声明要拉取的内容
FetchContent_Declare(
  json # 任意一个你喜欢的名字
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG        v3.11.2 # 建议指定一个具体的 release tag 版本
)

# 3. 拉取并让其可用
FetchContent_MakeAvailable(json)

# 包含头文件目录
include_directories(${PROJECT_SOURCE_DIR}/src)

# 设置LIB_SRC变量，包含库的源文件
set(LIB_SRC 
        src/log.cc
        src/util.cc    
    )

# 生成动态库
add_library(wcong SHARED ${LIB_SRC})

# 生成可执行文件
add_executable(test_log tests/test_log.cc)


# 链接wcong库到test可执行文件
target_link_libraries(wcong PUBLIC nlohmann_json::nlohmann_json)

# test 只需要链接 wcong 就够了，json 的依赖会通过 PUBLIC 自动传递过来
target_link_libraries(test_log PRIVATE wcong) 

# 设置输出目录
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

# 设置库文件输出目录
set(LIBRARY_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/lib)
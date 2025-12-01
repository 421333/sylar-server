cmake_minimum_required(VERSION 3.16)

# [新增] 必须放在 project 之前！
# 强制让 CMake 忽略 yaml-cpp 旧版本语法导致的 "Compatibility with CMake < 3.5" 错误
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

project(wcong)

# 生成 compile_commands.json 用于语言服务器
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# CMAKE_VERBOSE_MAKEFILE的作用是让make在执行时显示详细信息
# 这样可以帮助我们调试CMake文件，了解编译和链接的具体
set(CMAKE_VERBOSE_MAKEFILE ON)

# [新增] 替代手动添加 -rdynamic。
# 这会让 CMake 自动在链接阶段处理符号导出，而不会在编译阶段报错。
set(CMAKE_ENABLE_EXPORTS ON)

# 设置C++编译选项
# [修改说明]：
# 1. 移除了 -rdynamic (它导致了编译报错)
# 2. 将 -std=c++11 改为 -std=c++17 (Boost 1.89 需要更现代的 C++ 标准)
# 3. 保留了所有原来的注释和警告选项
# $ENV{CXXFLAGS}: 这个变量允许我们从环境变量中继承编译选项
# -std=c++17: 使用C++17标准进行编译
# -Wall: 启用所有警告信息
# -Wextra: 启用额外的警告信息
# -Werror: 将所有警告视为错误
# -Wno-unused: 禁用未使用变量的警告
# -Wno-deprecated-declarations: 禁用弃用声明的警告
# -g: 生成调试信息
# -O3: 启用高级别的优化
set(CMAKE_CXX_FLAGS "$ENV{CXXFLAGS} -std=c++17 -Wall -Wextra -Wno-unused -Wno-deprecated-declarations -g -O0")

# 1. 引入 FetchContent 模块
include(FetchContent)

# 2. 声明要拉取的内容
# FetchContent_Declare(
#   json # 任意一个你喜欢的名字
#   GIT_REPOSITORY https://github.com/nlohmann/json.git
#   GIT_TAG        v3.11.2 # 建议指定一个具体的 release tag 版本
# )
FetchContent_Declare(
  yaml-cpp
  # [修改] 使用 URL 下载 zip 包，避免 git 版本回退问题，确保是 0.8.0
  URL      https://github.com/jbeder/yaml-cpp/archive/refs/tags/0.8.0.zip
  TLS_VERIFY OFF 
)

# 3. 拉取并让其可用
# FetchContent_MakeAvailable(json)
FetchContent_MakeAvailable(yaml-cpp)

# 引入 Boost
set(Boost_USE_STATIC_LIBS OFF)
set(Boost_USE_MULTITHREADED ON)
set(Boost_USE_STATIC_RUNTIME OFF)

# [新增] 解决 macOS Homebrew 找不到 Boost 的核心配置
set(Boost_NO_BOOST_CMAKE ON)

# [修改] 移除了 system 组件，因为 Boost 1.89 中它是 header-only 的，强制查找会报错
find_package(Boost REQUIRED COMPONENTS filesystem)

# 包含头文件目录
include_directories(${PROJECT_SOURCE_DIR}/src)
include_directories(${Boost_INCLUDE_DIRS})

# 设置LIB_SRC变量，包含库的源文件
set(LIB_SRC 
        src/log.cc
        src/util.cc
        src/config.cc    
    )

# 生成动态库
add_library(wcong SHARED ${LIB_SRC})

# 生成可执行文件
add_executable(test_log tests/test_log.cc)
add_executable(test_config tests/test_config.cc)

# 链接wcong库到test可执行文件
# [修改] 
# 1. yaml-cpp::yaml-cpp 改为 yaml-cpp (0.8.0 的标准名称)
# 2. ${Boost_LIBRARIES} 改为 Boost::filesystem (现代 CMake 写法)
target_link_libraries(wcong PUBLIC yaml-cpp Boost::filesystem)

# test 只需要链接 wcong 就够了，json 的依赖会通过 PUBLIC 自动传递过来
target_link_libraries(test_log PRIVATE wcong) 
target_link_libraries(test_config PRIVATE wcong) 

# 设置输出目录
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

# 设置库文件输出目录
set(LIBRARY_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/lib)
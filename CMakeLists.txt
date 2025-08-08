cmake_minimum_required(VERSION 3.11 FATAL_ERROR)

project(alibabacloud_ha_3engine-vector VERSION "1.0.0")



# <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< General set up >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> #
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++17")
set(CMAKE_INSTALL_PREFIX "${PROJECT_SOURCE_DIR}/${PROJECT_NAME}_build")
#SET(CMAKE_FIND_LIBRARY_SUFFIXES "${CMAKE_FIND_LIBRARY_SUFFIXES}" "_d.dylib")
SET(CMAKE_FIND_LIBRARY_SUFFIXES "${CMAKE_FIND_LIBRARY_SUFFIXES}" ".so")
message("C++ compiler flags: ${CMAKE_CXX_FLAGS}")

if (CMAKE_CXX_COMPILER_LOADED)
    message(STATUS "The C++ compiler ID is: ${CMAKE_CXX_COMPILER_ID}")
    message(STATUS "The C++ compiler version is: ${CMAKE_CXX_COMPILER_VERSION}")
endif ()

if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif ()
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

#add debug configuration
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0")

# <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< Target set up >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> #=
include_directories(${CMAKE_SOURCE_DIR}/include)

#定义源文件 创建动态库 动态库的后缀由操作环境动态指定
set(SOURCE_FILES
        src/Client.cpp
        src/Util.cpp)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES}) 

        
target_include_directories(${PROJECT_NAME}
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include)

set_target_properties(${PROJECT_NAME}
        PROPERTIES
        POSITION_INDEPENDENT_CODE 1
        SOVERSION ${PROJECT_VERSION_MAJOR}
        OUTPUT_NAME "${PROJECT_NAME}"
        DEBUG_POSTFIX "_d"
        PUBLIC_HEADER "${headers}"
        MACOSX_RPATH ON
        WINDOWS_EXPORT_ALL_SYMBOLS ON)

# <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< External set up >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> #
#add_subdirectory(external)
find_package(OpenSSL REQUIRED)
find_package(Boost REQUIRED COMPONENTS system filesystem thread chrono)
#find_package(cpprestsdk QUIET)
find_library(CURL_LIB curl)

if(CMAKE_HOST_WIN32)
  ExternalProject_Get_Property(curl INSTALL_DIR)
    set(curl_install_dir ${INSTALL_DIR})
    add_dependencies(${PROJECT_NAME}
            curl)
    target_include_directories(${PROJECT_NAME}
            PRIVATE	${curl_install_dir}/include)
    target_link_libraries(${PROJECT_NAME}
            OpenSSL::SSL OpenSSL::Crypto
            ${Boost_LIBRARIES}
            Crypt32
            Rpcrt4
            Ws2_32
            debug ${curl_install_dir}/lib/libcurl-d.lib
            optimized ${curl_install_dir}/lib/libcurl.lib
            )
    target_compile_definitions(${PROJECT_NAME}
            PRIVATE CURL_STATICLIB
            _CRT_SECURE_NO_WARNINGS)
elseif(APPLE)
  find_library(CFLIB CoreFoundation)
  #find_library(UTIL_LIB alibabacloud_ha_3engine-vector ${CMAKE_CURRENT_SOURCE_DIR}/deps/lib)
  target_include_directories(${PROJECT_NAME}
            PRIVATE	${curl_install_dir}/include)
  target_link_libraries(${PROJECT_NAME} 
      OpenSSL::SSL OpenSSL::Crypto
      ${Boost_LIBRARIES}
      ${CFLIB}
      ${CURL_LIB} 
            )
  target_compile_definitions(${PROJECT_NAME} PRIVATE GUID_CFUUID)
else()
  target_include_directories(${PROJECT_NAME}
            PRIVATE	${curl_install_dir}/include)
  target_link_libraries(${PROJECT_NAME} 
      OpenSSL::SSL OpenSSL::Crypto
      ${Boost_LIBRARIES}
      ${CURL_LIB} 
      pthread
      dl
            )
endif()


# <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< Install set up >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> #
message(STATUS "${PROJECT_NAME} : Project will be installed to ${CMAKE_INSTALL_PREFIX}")

include(GNUInstallDirs)

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/${CMAKE_INSTALL_BINDIR})

set(INSTALL_LIBDIR ${CMAKE_INSTALL_LIBDIR} CACHE PATH "Installation directory for libraries")
set(INSTALL_BINDIR ${CMAKE_INSTALL_BINDIR} CACHE PATH "Installation directory for executables")
set(INSTALL_INCLUDEDIR ${CMAKE_INSTALL_INCLUDEDIR} CACHE PATH "Installation directory for header files")
if(WIN32 AND NOT CYGWIN)
    set(DEF_INSTALL_CMAKEDIR CMake)
else()
    set(DEF_INSTALL_CMAKEDIR share/cmake/${PROJECT_NAME})
endif()
set(INSTALL_CMAKEDIR ${DEF_INSTALL_CMAKEDIR} CACHE PATH "Installation directory for CMake files")

foreach(p LIB BIN INCLUDE CMAKE)
    file(TO_NATIVE_PATH ${CMAKE_INSTALL_PREFIX}/${INSTALL_${p}DIR} _path )
    message(STATUS "Installing ${p} components to ${_path}")
    unset(_path)
endforeach()

# Prepare RPATH
file(RELATIVE_PATH _rel ${CMAKE_INSTALL_PREFIX}/${INSTALL_BINDIR} ${CMAKE_INSTALL_PREFIX})
if(APPLE)
    set(_rpath "@loader_path/${_rel}")
else()
    set(_rpath "\$ORIGIN/${_rel}")
endif()
file(TO_NATIVE_PATH "${_rpath}/${INSTALL_LIBDIR}" install_RPATH)

set_target_properties(${PROJECT_NAME}
        PROPERTIES
        MACOSX_RPATH ON
        SKIP_BUILD_RPATH OFF
        BUILD_WITH_INSTALL_RPATH OFF
        INSTALL_RPATH "${install_RPATH}"
        INSTALL_RPATH_USE_LINK_PATH ON)

install(
        TARGETS
        ${PROJECT_NAME}
        EXPORT
        alibabacloud_ha_3engine-vectorTargets
        ARCHIVE
        DESTINATION ${INSTALL_LIBDIR}
        COMPONENT lib
        RUNTIME
        DESTINATION ${INSTALL_BINDIR}
        COMPONENT bin
        LIBRARY
        DESTINATION ${INSTALL_LIBDIR}
        COMPONENT lib
        PUBLIC_HEADER
        DESTINATION ${INSTALL_INCLUDEDIR}/alibabacloud
        COMPONENT dev
)

# Install cmake config
install(
        EXPORT
        alibabacloud_ha_3engine-vectorTargets
        NAMESPACE
        "alibabacloud_ha_3engine-vector::"
        DESTINATION
        ${INSTALL_CMAKEDIR}
        COMPONENT
        dev
)
include(CMakePackageConfigHelpers)

write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
)
configure_package_config_file(
        ${PROJECT_SOURCE_DIR}/cmake/${PROJECT_NAME}Config.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
        INSTALL_DESTINATION ${INSTALL_CMAKEDIR}
)
install(
        FILES
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
        DESTINATION
        ${INSTALL_CMAKEDIR}
)

#install head files
install(
    DIRECTORY ${CMAKE_SOURCE_DIR}/include/
    DESTINATION ${INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h"
)

# # 指定 CMake 最低版本
# cmake_minimum_required(VERSION 3.11)

# # 定义项目名称和语言
# project(alibabacloud_ha3_sdk VERSION 1.0.0 LANGUAGES CXX)

# # 设置 C++ 标准
# set(CMAKE_CXX_STANDARD 17)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)

# # 查找依赖库
# find_package(PkgConfig REQUIRED)
# find_package(OpenSSL REQUIRED)
# find_package(Boost REQUIRED)
# find_package(CURL REQUIRED)
# find_package(Threads REQUIRED)

# # 检查是否找到 CURL
# if(NOT CURL_FOUND)
#     message(FATAL_ERROR "CURL library not found")
# endif()

# # 包含头文件目录
# include_directories(
#     ${CMAKE_CURRENT_SOURCE_DIR}/include
#     ${CURL_INCLUDE_DIRS}
# )

# # 定义源文件
# set(SOURCES
#     src/Client.cpp
#     src/Util.cpp
# )

# # 创建共享库
# add_library(${PROJECT_NAME} SHARED ${SOURCES})

# # 链接依赖库
# target_link_libraries(${PROJECT_NAME}
#     ${CURL_LIBRARIES}
#     OpenSSL::SSL OpenSSL::Crypto
#     ${Boost_LIBRARIES}
#     Crypt32 
#     Rpcrt4
#     Ws2_32
#     Threads::Threads
# )

# # 设置库的属性
# set_target_properties(${PROJECT_NAME} PROPERTIES
#     VERSION ${PROJECT_VERSION}
#     SOVERSION 1
# )

# # 安装规则
# install(TARGETS ${PROJECT_NAME}
#     LIBRARY DESTINATION lib
#     ARCHIVE DESTINATION lib
#     RUNTIME DESTINATION bin
# )

# # 安装头文件
# install(DIRECTORY include/
#     DESTINATION include
#     FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h"
# )

# # 创建 pkg-config 文件
# configure_file(
#     "${CMAKE_CURRENT_SOURCE_DIR}/cmake/pkg.config"
#     "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.pc"
#     @ONLY
# )

# install(FILES "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.pc"
#     DESTINATION lib/pkgconfig
# )
cmake_minimum_required(VERSION 3.23)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# set(CMAKE_BUILD_TYPE Debug )

# force GLM build options
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)

# setting for building on deb
option(BUILD_ON_DEBIAN "build the project on debian" off)
# option to set the asset path for building vs installing
option(INSTALL_ASSETS "install assets in data dir" off)

project(openGlProject VERSION 0.1)

find_package( OpenGL REQUIRED )

# add glad as library
add_library(glad STATIC extern/vendor/glad.c)
target_include_directories(glad PUBLIC ${CMAKE_SOURCE_DIR}/extern/vendor)

# add ufbx as library
add_library(ufbx STATIC extern/vendor/ufbx.c)
target_include_directories(ufbx PUBLIC ${CMAKE_SOURCE_DIR}/extern/vendor)

#cmake target
add_executable(Renderboy main.cpp)
target_include_directories(Renderboy PUBLIC ${CMAKE_SOURCE_DIR}/include)

# include all vendor headers 
target_include_directories(Renderboy PUBLIC ${CMAKE_SOURCE_DIR}/extern/vendor)
add_subdirectory(src)

include(GNUInstallDirs)
# adds ASSET_DIR macro to project
if(INSTALL_ASSETS)
    target_compile_definitions(Renderboy PRIVATE ASSET_DIR="${CMAKE_INSTALL_FULL_DATADIR}/Renderboy")
endif()
# install dir for GNU, BINDIR and DATADIR are defined by GNU in usr/bin and usr/share
install(TARGETS Renderboy RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY assets/ DESTINATION ${CMAKE_INSTALL_DATADIR}/Renderboy)

# link glfw extern 
if(BUILD_ON_DEBIAN)
    find_package(glfw3 REQUIRED)
else()
    add_subdirectory(extern/glfw)
endif()

# link GLM
if(BUILD_ON_DEBIAN)
    find_package(glm REQUIRED)
else()
    #if(NOT glm_FOUND)
    add_subdirectory(extern/glm)
endif()

target_link_libraries(Renderboy glad)
target_link_libraries(Renderboy ufbx)
target_link_libraries(Renderboy glfw)
target_link_libraries(Renderboy glm::glm)
target_link_libraries(Renderboy OpenGL::GL)

#copys files in the asset folder to the output(build) folder
if(NOT INSTALL_ASSETS)
    add_custom_command(TARGET Renderboy POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
                ${CMAKE_SOURCE_DIR}/assets
                $<TARGET_FILE_DIR:Renderboy>/assets
    )
endif()


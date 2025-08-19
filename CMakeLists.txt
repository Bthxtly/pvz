# Define the minimum version of CMake required
cmake_minimum_required(VERSION 3.10)

# Define the project name
project(pvz)

# Set the C++ standard
set(CMAKE_CXX_STANDDARD 11)

find_package(SDL2 REQUIRED)
find_package(SDL2_mixer REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(SDL2_ttf REQUIRED)

# Add source files to the project
file(GLOB GUI_SRC CONFIGURE_DEPENDS "gui/*.hpp" "gui/*.cpp")
file(GLOB PLANTS_SRC CONFIGURE_DEPENDS "plants/*.hpp" "plants/*.cpp")
file(GLOB ZOMBIES_SRC CONFIGURE_DEPENDS "zombies/*.hpp" "zombies/*.cpp")
file(GLOB BULLETS_SRC CONFIGURE_DEPENDS "bullets/*.hpp" "bullets/*.cpp")
file(GLOB CONSTANTS_SRC CONFIGURE_DEPENDS "constants/*.hpp" "constants/*.cpp")
file(GLOB MISCELLANEOUS_SRC CONFIGURE_DEPENDS "misc/*.hpp" "misc/*.cpp")
file(GLOB CURRENT_SRC CONFIGURE_DEPENDS "*.hpp" "*.cpp")
add_executable(
  ${PROJECT_NAME}
  ${CURRENT_SRC}
  ${GUI_SRC}
  ${PLANTS_SRC}
  ${ZOMBIES_SRC}
  ${BULLETS_SRC}
  ${CONSTANTS_SRC}
  ${MISCELLANEOUS_SRC})

target_link_libraries(pvz PRIVATE SDL2::SDL2 SDL2_mixer::SDL2_mixer
                                  SDL2_image::SDL2_image SDL2_ttf::SDL2_ttf)

# Set the output directory for executables
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_CURRENT_SOURCE_DIR})

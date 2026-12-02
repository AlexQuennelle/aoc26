get_filename_component(Dirname "${CMAKE_CURRENT_LIST_DIR}" NAME)
project(
    "${Dirname}"
    LANGUAGES CXX
)
add_executable(${Dirname} main.cpp)

set_target_properties(
    "${PROJECT_NAME}"
  PROPERTIES RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_LIST_DIR}/../bin"
             RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_LIST_DIR}/../\
bin/${CMAKE_PROJECT_NAME}_${CMAKE_PROJECT_VERSION}"
)

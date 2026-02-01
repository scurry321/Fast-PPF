cmake_minimum_required(VERSION 2.8 FATAL_ERROR)

project(FastPPF)

add_subdirectory(include)

add_executable (FastPPF demo.cpp)
target_link_libraries (FastPPF PPF)
target_include_directories(FastPPF PUBLIC ${PCL_INCLUDE_DIRS} ${PCLFUNCTION_INCLUDE_DIR} ${PPF_INCLUDE_DIR})

# Add no-GUI version for WSL compatibility
add_executable (FastPPF_NoGUI demo_no_gui.cpp)
target_link_libraries (FastPPF_NoGUI PPF)
target_include_directories(FastPPF_NoGUI PUBLIC ${PCL_INCLUDE_DIRS} ${PCLFUNCTION_INCLUDE_DIR} ${PPF_INCLUDE_DIR})

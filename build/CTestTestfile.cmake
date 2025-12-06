# CMake generated Testfile for 
# Source directory: /mnt/c/Sam/Uni/UBC/MASTER/524/robotic_arm_simulator_
# Build directory: /mnt/c/Sam/Uni/UBC/MASTER/524/robotic_arm_simulator_/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(GoogleTests "UnitTests")
set_tests_properties(GoogleTests PROPERTIES  _BACKTRACE_TRIPLES "/mnt/c/Sam/Uni/UBC/MASTER/524/robotic_arm_simulator_/CMakeLists.txt;109;add_test;/mnt/c/Sam/Uni/UBC/MASTER/524/robotic_arm_simulator_/CMakeLists.txt;0;")
subdirs("_deps/googletest-build")

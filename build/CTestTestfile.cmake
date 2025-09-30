# CMake generated Testfile for 
# Source directory: /home/lipton/mai_oop_lab_02
# Build directory: /home/lipton/mai_oop_lab_02/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(MyProjectTests "/home/lipton/mai_oop_lab_02/build/tests")
set_tests_properties(MyProjectTests PROPERTIES  _BACKTRACE_TRIPLES "/home/lipton/mai_oop_lab_02/CMakeLists.txt;33;add_test;/home/lipton/mai_oop_lab_02/CMakeLists.txt;0;")
subdirs("_deps/googletest-build")

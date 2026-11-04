# CMake generated Testfile for 
# Source directory: /home/sumit/projects/Mini-Project-Linear-Algebra/worklet-2
# Build directory: /home/sumit/projects/Mini-Project-Linear-Algebra/worklet-2/build-coverage
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
include("/home/sumit/projects/Mini-Project-Linear-Algebra/worklet-2/build-coverage/test_phase4[1]_include.cmake")
add_test(test_rank "/home/sumit/projects/Mini-Project-Linear-Algebra/worklet-2/build-coverage/test_rank")
set_tests_properties(test_rank PROPERTIES  _BACKTRACE_TRIPLES "/home/sumit/projects/Mini-Project-Linear-Algebra/worklet-2/CMakeLists.txt;34;add_test;/home/sumit/projects/Mini-Project-Linear-Algebra/worklet-2/CMakeLists.txt;0;")
add_test(test_linear_algebra "/home/sumit/projects/Mini-Project-Linear-Algebra/worklet-2/build-coverage/test_linear_algebra")
set_tests_properties(test_linear_algebra PROPERTIES  _BACKTRACE_TRIPLES "/home/sumit/projects/Mini-Project-Linear-Algebra/worklet-2/CMakeLists.txt;38;add_test;/home/sumit/projects/Mini-Project-Linear-Algebra/worklet-2/CMakeLists.txt;0;")
subdirs("_deps/googletest-build")

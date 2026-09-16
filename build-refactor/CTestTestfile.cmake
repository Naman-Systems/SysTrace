# CMake generated Testfile for 
# Source directory: /home/naman/Music/SysTrace
# Build directory: /home/naman/Music/SysTrace/build-refactor
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[systrace_tests]=] "/home/naman/Music/SysTrace/build-refactor/systrace_tests")
set_tests_properties([=[systrace_tests]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/naman/Music/SysTrace/CMakeLists.txt;65;add_test;/home/naman/Music/SysTrace/CMakeLists.txt;0;")
add_test([=[StatisticsTest]=] "/home/naman/Music/SysTrace/build-refactor/StatisticsTest")
set_tests_properties([=[StatisticsTest]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/naman/Music/SysTrace/CMakeLists.txt;88;add_test;/home/naman/Music/SysTrace/CMakeLists.txt;0;")
add_test([=[SyscallTableTest]=] "/home/naman/Music/SysTrace/build-refactor/SyscallTableTest")
set_tests_properties([=[SyscallTableTest]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/naman/Music/SysTrace/CMakeLists.txt;96;add_test;/home/naman/Music/SysTrace/CMakeLists.txt;0;")
subdirs("_deps/ftxui-build")
subdirs("_deps/spdlog-build")
subdirs("_deps/nlohmann_json-build")

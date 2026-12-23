# CMake generated Testfile for 
# Source directory: /root/bmp-watermark-project
# Build directory: /root/bmp-watermark-project/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(bmp_tests "/root/bmp-watermark-project/build/watermark_tests" "/root/bmp-watermark-project/examples")
set_tests_properties(bmp_tests PROPERTIES  _BACKTRACE_TRIPLES "/root/bmp-watermark-project/CMakeLists.txt;14;add_test;/root/bmp-watermark-project/CMakeLists.txt;0;")
add_test(cli_example "/root/bmp-watermark-project/build/watermark" "/root/bmp-watermark-project/examples/original.bmp" "/root/bmp-watermark-project/examples/watermark.bmp" "/root/bmp-watermark-project/build/cli_result.bmp")
set_tests_properties(cli_example PROPERTIES  _BACKTRACE_TRIPLES "/root/bmp-watermark-project/CMakeLists.txt;16;add_test;/root/bmp-watermark-project/CMakeLists.txt;0;")
add_test(cli_no_arguments "/root/bmp-watermark-project/build/watermark")
set_tests_properties(cli_no_arguments PROPERTIES  WILL_FAIL "TRUE" _BACKTRACE_TRIPLES "/root/bmp-watermark-project/CMakeLists.txt;21;add_test;/root/bmp-watermark-project/CMakeLists.txt;0;")

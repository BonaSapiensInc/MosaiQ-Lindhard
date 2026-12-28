add_executable(test_polylog_fp256 test_polylog_fp256.cpp)
target_link_libraries(test_polylog_fp256 PRIVATE mosaiq::lindhard_fp256 mosaiq::mpfr)
target_compile_options(test_polylog_fp256 PRIVATE -UNDEBUG)

add_test(NAME Fp256P3ReferenceTest COMMAND test_polylog_fp256 reference)
add_test(NAME Fp256G3ConjugacyTest COMMAND test_polylog_fp256 g3)
add_test(NAME Fp256G6CancellationTest COMMAND test_polylog_fp256 g6)
add_test(NAME Fp256UnsupportedTest COMMAND test_polylog_fp256 unsupported)
set_tests_properties(Fp256P3ReferenceTest PROPERTIES TIMEOUT 600)

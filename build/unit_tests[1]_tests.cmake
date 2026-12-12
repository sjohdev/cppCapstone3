add_test([=[TestSuiteName.TestName]=]  /home/badblob/coding/cppdev/cppCapstone3/build/unit_tests [==[--gtest_filter=TestSuiteName.TestName]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[TestSuiteName.TestName]=]  PROPERTIES DEF_SOURCE_LINE /home/badblob/coding/cppdev/cppCapstone3/tests/module1_utest.cpp:5 WORKING_DIRECTORY /home/badblob/coding/cppdev/cppCapstone3/build SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==])
set(  unit_tests_TESTS TestSuiteName.TestName)

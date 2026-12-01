add_executable(test_scalar main.cpp)
target_link_libraries(test_scalar PRIVATE rungekutta)

add_test(NAME scalar COMMAND test_scalar)
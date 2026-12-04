add_executable(test_pendulum main.cpp)
target_link_libraries(test_pendulum PRIVATE rungekutta)

add_test(NAME pendulum COMMAND test_pendulum)
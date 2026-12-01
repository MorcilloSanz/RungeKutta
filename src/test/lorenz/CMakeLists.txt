add_executable(test_lorenz main.cpp)
target_link_libraries(test_lorenz PRIVATE rungekutta)

add_test(NAME lorenz COMMAND test_lorenz)
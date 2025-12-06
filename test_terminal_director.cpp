// test_terminal_director.cpp
#include <cassert>
#include <sstream>
#include <iostream>
#include "../include/TerminalDirector.h"

void test_getInt() {
    TerminalDirector td;
    int val;

    // Simulate input
    std::istringstream input("3\n");
    std::cin.rdbuf(input.rdbuf());

    td.getInt(val);
    assert(val == 3);
}

void test_waitForEnter() {
    TerminalDirector td;
    std::istringstream input("\n");
    std::cin.rdbuf(input.rdbuf());

    td.waitForEnter();
    assert(true);
}

int main() {
    test_getInt();
    test_waitForEnter();
    std::cout << "\nAll tests passed.\n";
    return 0;
}

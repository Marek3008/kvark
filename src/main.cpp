/**
 * @file main.cpp
 * @brief Entry point and test generator for the Kvark macroinstruction optimizer.
 */

#include "Process/Process.h"

#include <iostream>

/**
 * @brief Generates a random test program of a given size with opcodes within a specified range.
 * @param minOpcode Minimum possible opcode value (inclusive).
 * @param maxOpcode Maximum possible opcode value (inclusive).
 * @param programSize Total number of instructions to generate.
 * @return A vector of randomly generated integer opcodes.
 */
std::vector<int> generateTestInstructions(int minOpcode, int maxOpcode, int programSize) {
    std::vector<int> program;
    for (int i = 0; i < programSize; i++) {
        program.push_back(rand() % (maxOpcode - minOpcode + 1) + minOpcode);
    }
    return program;
}

/**
 * @brief Main function that creates a random test instruction sequence and runs the compression process.
 * @return Exit status code (0 on success).
 */
int main(int argc, char** argv){
    Process* p = new Process(generateTestInstructions(1, 10, atoi(argv[1])));

    std::cout << p->ProgramSize() << std::endl;
    p->Run();
    std::cout << p->ProgramSize() << std::endl;

    return 0;
}
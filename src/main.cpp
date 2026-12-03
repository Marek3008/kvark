#include "Process/Process.h"

#include <iostream>

std::vector<int> generateTestInstructions(int minOpcode, int maxOpcode, int programSize) {
    std::vector<int> program;
    for (int i = 0; i < programSize; i++) {
        program.push_back(rand() % (maxOpcode - minOpcode + 1) + minOpcode);
    }
    return program;
}

int main(void){
    Process* p = new Process(generateTestInstructions(1, 10, 100000));

    std::cout << p->ProgramSize() << std::endl;
    p->Run();
    std::cout << p->ProgramSize() << std::endl;


    return 0;
}
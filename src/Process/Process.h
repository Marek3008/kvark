/**
 * @file Process.h
 * @brief Declaration of the Process class for Kvark processor macroinstruction optimization.
 */

#pragma once

#include <vector>
#include <string>
#include <utility>

/**
 * @class Process
 * @brief Compresses an instruction sequence by iteratively replacing the most frequent adjacent instruction pairs with new macroinstructions.
 */
class Process {
    private:
        /**
         * @struct Macro
         * @brief Represents a single macroinstruction definition mapping a new opcode to a pair of original opcodes.
         */
        struct Macro {
            int newOpcode;  ///< Newly assigned operation code for the macroinstruction.
            int oldFirst;   ///< Operation code of the first instruction in the replaced pair.
            int oldSecond;  ///< Operation code of the second instruction in the replaced pair.
        };
    
        std::vector<int> body;      ///< Current sequence of instruction opcodes representing the program.
        std::vector<Macro> macros;  ///< List of generated macroinstructions in order of creation.

        /**
         * @brief Finds the most frequent adjacent pair of opcodes in the current program.
         * @return The most frequent pair (lexicographically smallest on ties), or {-1, -1} if no pair occurs at least twice.
         */
        std::pair<int, int> FindMostNumerousPair() const;

        /**
         * @brief Finds the highest opcode value currently present in the program.
         * @return The maximum integer opcode in the program body.
         */
        int FindHighestOpcodeValue() const;

        /**
         * @brief Iteratively replaces the most frequent instruction pairs with new macroinstructions until no pair repeats.
         */
        void Simplify();

        /**
         * @brief Prints the current instruction sequence (program body) to standard output.
         */
        void PrintBody() const;

        /**
         * @brief Prints the currently most frequent adjacent pair to standard output.
         */
        void PrintMostNumerousPair() const;

        /**
         * @brief Prints all generated macroinstruction definitions to standard output.
         */
        void PrintMacros() const;

    public:
        /**
         * @brief Constructs a Process instance from a whitespace-separated string of opcodes.
         * @param input String containing space-separated integer opcodes.
         */
        Process(std::string input);

        /**
         * @brief Constructs a Process instance directly from a vector of opcodes.
         * @param input Vector containing integer opcodes.
         */
        Process(std::vector<int> input);

        /**
         * @brief Executes the macroinstruction compression and prints the resulting macros and compressed program.
         */
        void Run();

        /**
         * @brief Returns the current number of instructions in the program.
         * @return Number of opcodes currently stored in body.
         */
        int ProgramSize() const;
};
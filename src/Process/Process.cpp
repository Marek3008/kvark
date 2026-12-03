#include "Process.h"

#include <iostream>
#include <sstream>
#include <map>
#include <set>
#include <queue>

// Helper struct for the priority queue
struct PairCandidate {
    int count;
    std::pair<int, int> pair;

    // priority_queue puts the "largest" item on top:
    // 1. Higher count wins
    // 2. If counts are equal, smaller pair (lexicographically) wins
    bool operator<(const PairCandidate& other) const {
        if (count != other.count) {
            return count < other.count;
        }
        return pair > other.pair;
    }
};

Process::Process(const std::string input) {
    std::istringstream iss(input);
    int helperInt;

    while (iss >> helperInt) {
        this->body.push_back(helperInt);
    }
}

Process::Process(const std::vector<int> input) {
    this->body = input;
}

int Process::FindHighestOpcodeValue() const {
    int highest = 0;

    for (int opcode : body) {
        if (opcode > highest) highest = opcode;
    }

    return highest;
}

std::pair<int, int> Process::FindMostNumerousPair() const {
    int n = (int)body.size();
    std::map<std::pair<int, int>, int> counts;

    for (int i = 0; i + 1 < n; ++i) {
        counts[{body[i], body[i + 1]}]++;
    }

    std::pair<int, int> mostNumerousPair = {-1, -1};
    int highestCount = 1;

    for (const auto entry : counts) {
        if (entry.second > highestCount) {
            highestCount = entry.second;
            mostNumerousPair = entry.first;
        }
    }

    return mostNumerousPair;
}

void Process::Simplify() {
    int n = (int)body.size();
    if (n < 2) return;

    int nextOpcode = FindHighestOpcodeValue() + 1;

    std::vector<int> prev(n);
    std::vector<int> next(n);
    std::vector<bool> alive(n, true);

    for (int i = 0; i < n; i++) {
        prev[i] = i - 1;
        next[i] = (i + 1 < n) ? i + 1 : -1;
    }

    std::map<std::pair<int, int>, std::set<int>> pairPositions;
    for (int i = 0; i + 1 < n; i++) {
        pairPositions[{body[i], body[i + 1]}].insert(i);
    }

    std::priority_queue<PairCandidate> pq;
    for (const auto entry : pairPositions) {
        if (entry.second.size() >= 2) {
            pq.push({(int)entry.second.size(), entry.first});
        }
    }

    while (!pq.empty()) {
        PairCandidate top = pq.top();
        pq.pop();

        auto it = pairPositions.find(top.pair);
        if (it == pairPositions.end() || (int)it->second.size() != top.count) continue;
        if (top.count < 2) break;

        std::pair<int, int> toReplace = top.pair;
        macros.push_back({nextOpcode, toReplace.first, toReplace.second});

        std::vector<int> positions(it->second.begin(), it->second.end());

        for (int i : positions) {
            if (!alive[i]) continue;

            int j = next[i];
            if (j == -1 || !alive[j]) continue;
            if (body[i] != toReplace.first || body[j] != toReplace.second) continue;

            int leftNeighbor = prev[i];
            int rightNeighbor = next[j];

            if (leftNeighbor != -1) {
                std::pair<int, int> leftPair = {body[leftNeighbor], body[i]};
                pairPositions[leftPair].erase(leftNeighbor);
                if (pairPositions[leftPair].size() >= 2) {
                    pq.push({(int)pairPositions[leftPair].size(), leftPair});
                }
            }

            pairPositions[toReplace].erase(i);

            if (rightNeighbor != -1) {
                std::pair<int, int> rightPair = {body[j], body[rightNeighbor]};
                pairPositions[rightPair].erase(j);
                if (pairPositions[rightPair].size() >= 2) {
                    pq.push({(int)pairPositions[rightPair].size(), rightPair});
                }
            }

            body[i] = nextOpcode;
            alive[j] = false;
            next[i] = rightNeighbor;
            if (rightNeighbor != -1) prev[rightNeighbor] = i;

            if (leftNeighbor != -1) {
                std::pair<int, int> newLeftPair = {body[leftNeighbor], body[i]};
                pairPositions[newLeftPair].insert(leftNeighbor);
                if (pairPositions[newLeftPair].size() >= 2) pq.push({(int)pairPositions[newLeftPair].size(), newLeftPair});
            }

            if (rightNeighbor != -1) {
                std::pair<int, int> newRightPair = {body[i], body[rightNeighbor]};
                pairPositions[newRightPair].insert(i);
                if (pairPositions[newRightPair].size() >= 2) pq.push({(int)pairPositions[newRightPair].size(), newRightPair});
            }
        }

        if (pairPositions[toReplace].empty()) {
            pairPositions.erase(toReplace);
        }

        nextOpcode++;
    }

    std::vector<int> finalBody;
    for (int i = 0; i < n; i++) {
        if (alive[i]) finalBody.push_back(body[i]);
    }
    body = std::move(finalBody);
}

void Process::PrintBody() const {
    std::cout << "Program:" << std::endl;
    for (int num : this->body) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
}

void Process::PrintMostNumerousPair() const {
    std::pair<int, int> pair = FindMostNumerousPair();
    std::cout << pair.first << " " << pair.second << std::endl;
}

void Process::PrintMacros() const {
    std::cout << "Makroinštrukcie:" << std::endl;
    for (const auto& macro : macros) {
        std::cout << macro.newOpcode << " -> " << macro.oldFirst << " " << macro.oldSecond << std::endl;
    }
}

void Process::Run() {
    Simplify();
    PrintMacros();
    PrintBody();
}

int Process::ProgramSize() const {
    return body.size();
}
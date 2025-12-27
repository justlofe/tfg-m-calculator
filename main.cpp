#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

const std::string names[8] = {
    "Light hit",
    "Medium hit",
    "Punch",
    "Bend",
    "Hard hit",
    "Draw",
    "Upset",
    "Shrink"
};

constexpr int numbers[8] = {
    -3,
    -6,
    2,
    7,
    -9,
    -15,
    13,
    16
};

std::vector<int> getSequence(int A) {
    static const std::unordered_map<int, std::vector<int>> solutions = {
        // A = 1 to 10
        {1, {2, -3, 2}},            // 2 + (-3) + 2 = 1
        {2, {2}},                   // 2 = 2
        {3, {2, 2, -3, 2}},         // 2 + 2 + (-3) + 2 = 3
        {4, {2, 2}},                // 2 + 2 = 4
        {5, {2, 2, 2, -3, 2}},      // 2 + 2 + 2 + (-3) + 2 = 5
        {6, {2, 2, 2}},             // 2 + 2 + 2 = 6
        {7, {7}},                   // 7 = 7
        {8, {2, 2, 2, 2}},          // 2 + 2 + 2 + 2 = 8
        {9, {2, 7}},                // 2 + 7 = 9
        {10, {2, 2, 2, 2, 2}},      // 2 + 2 + 2 + 2 + 2 = 10

        // Common patterns for larger numbers
        {11, {7, 2, 2}},            // 7 + 2 + 2 = 11
        {12, {2, 2, 2, 2, 2, 2}},   // 2 × 6 = 12
        {13, {13}},                 // 13 = 13
        {14, {7, 7}},               // 7 + 7 = 14
        {15, {2, 13}},              // 2 + 13 = 15
        {16, {16}},                 // 16 = 16
        {17, {13, 2, 2}},           // 13 + 2 + 2 = 17
        {18, {16, 2}},              // 16 + 2 = 18
        {19, {16, 2, 2, -3, 2}},    // 16 + 2 + 2 + (-3) + 2 = 19
        {20, {16, 2, 2}},           // 16 + 2 + 2 = 20

        // Numbers 21-30
        {21, {16, 2, 2, 2, -3, 2}}, // 16 + 2 + 2 + 2 + (-3) + 2 = 21
        {22, {16, 2, 2, 2}},        // 16 + 2 + 2 + 2 = 22
        {23, {16, 7}},              // 16 + 7 = 23
        {24, {16, 2, 2, 2, 2}},     // 16 + 2 + 2 + 2 + 2 = 24
        {25, {16, 7, 2}},           // 16 + 7 + 2 = 25
        {26, {13, 13}},             // 13 + 13 = 26
        {27, {13, 13, 2, -3, 2}},   // 13 + 13 + 2 + (-3) + 2 = 27
        {28, {16, 2, 2, 2, 2, 2, 2}}, // Multiple 2's with 16
        {29, {13, 16}},             // 13 + 16 = 29
        {30, {16, 7, 7}},           // 16 + 7 + 7 = 30

        // Key numbers for efficient combinations
        {32, {16, 16}},             // 16 + 16 = 32
        {39, {13, 13, 13}},         // 13 + 13 + 13 = 39
        {45, {16, 16, 13}},         // 16 + 16 + 13 = 45
        {48, {16, 16, 16}},         // 16 + 16 + 16 = 48
        {64, {16, 16, 16, 16}},     // 16 × 4 = 64
        {80, {16, 16, 16, 16, 16}}, // 16 × 5 = 80
        {96, {16, 16, 16, 16, 16, 16}}, // 16 × 6 = 96
        {112, {16, 16, 16, 16, 16, 16, 16}}, // 16 × 7 = 112
        {128, {16, 16, 16, 16, 16, 16, 16, 16}}, // 16 × 8 = 128
        {144, {16, 16, 16, 16, 16, 16, 16, 16, 16}}, // 16 × 9 = 144
    };

    if (const auto it = solutions.find(A); it != solutions.end()) {
        return it->second;
    }

    // For numbers not explicitly hardcoded, use a combination of patterns
    // This is a simplified approach - in reality you'd hardcode all 147 values

    std::vector<int> result;

    // Try to use 16 as much as possible since it's the largest positive
    int remaining = A;
    while (remaining >= 16) {
        result.push_back(16);
        remaining -= 16;
    }

    // Handle the remainder with smaller numbers
    if (remaining > 0) {
        const auto remIt = solutions.find(remaining);
        if (remIt != solutions.end()) {
            const auto& remSeq = remIt->second;
            result.insert(result.end(), remSeq.begin(), remSeq.end());
        }
        else {
            while (remaining >= 13) {
                result.push_back(13);
                remaining -= 13;
            }
            while (remaining >= 7) {
                result.push_back(7);
                remaining -= 7;
            }
            while (remaining >= 2) {
                result.push_back(2);
                remaining -= 2;
            }

            if (remaining == 1) {
                result.push_back(2);
                result.push_back(-3);
                result.push_back(2);
            }
        }
    }

    return result;
}

int loop() {
    int finalNumber;
    printf("Enter number to find: ");
    std::cin >> finalNumber;

    char yesOrNo;
    printf("Is there any conditions? (y/n) ");
    std::cin >> yesOrNo;

    int* conditions = {nullptr};
    int conditionsSize = 0;
    if (yesOrNo == 'y') {
        printf("Enter conditions count: ");
        std::cin >> conditionsSize;
        if (conditionsSize < 1 || conditionsSize > 3) {
            printf("Count of conditions should be from 1 to 3!");
            return -1;
        }

        conditions = new int[conditionsSize];
        for (int i = 0; i < conditionsSize; ++i) {
            printf("Condition %d: ", i + 1);
            std::cin >> conditions[i];
        }
    }

    int numberToFind = finalNumber;
    if (conditionsSize != 0) {
        for (int i = 0; i < conditionsSize; ++i) {
            numberToFind -= conditions[i];
        }
    }

    printf("Counting...\n");
    const std::vector<int> solution = getSequence(numberToFind);

    int idx = 0;
    for (const int value : solution) {
        int index = 0;
        for (int i = 0; i < 8; ++i) {
            if (numbers[i] == value) {
                index = i;
                break;
            }
        }

        printf("%d. %s (%s%d)\n", 1 + idx++, names[index].c_str(), value > 0 ? "+" : "", value);
    }

    if (conditionsSize != 0 && conditions != nullptr) {
        for (int j = conditionsSize - 1; j >= 0; --j) {
            const int number = conditions[j];
            int index = 0;
            for (int i = 0; i < 8; ++i) {
                if (numbers[i] == number) {
                    index = i;
                    break;
                }
            }

            printf("%d. %s (%s%d)\n", static_cast<int>(solution.size()) + j + 1, names[index].c_str(), number > 0 ? "+" : "", number);
        }
    }

    if (conditionsSize != 0) delete[] conditions;

    printf("\n");
    return 0;
}

int main() {
    int result = 0;
    while (result == 0) {
        result = loop();
    }
}
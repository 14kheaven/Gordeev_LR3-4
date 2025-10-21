#include <iostream>
#include <map>
#include "Gordeev_LR3-4_Matrix.h"
#include "Gordeev_LR3-4_Methods.h"
#include <functional>
using namespace std;


struct MenuItem {
    std::string label;
    std::function<void()> action;
};

void demonstrateSumOfMatrices() {
    if (matrixVector.empty()) {
        std::cout << "No matrices for the operation\n";
        return;
    }
    
    Matrix sum = sumOfMatrices(matrixVector);
    std::cout << "Sum of all matrices\n" << sum;
    matrixVector.push_back(sum); // Сохраняем результат
}

int main() {
    std::map<int, MenuItem> menuItems = {
        {1, {"Constructors demonstration", demonstrateConstructors}},
        {2, {"Methods demonstration", demonstrateMatrixMethods}},
        {3, {"Display all matrices", displayAllMatrices}},
        {4, {"Sum matrices", demonstrateSumOfMatrices}},
        {5, {"Exit", [](){ std::cout << "Exiting the program.\n"; } }}
    };

    int choice;
    do {
        std::cout << "\nMenu:\n";
        for (const auto& item : menuItems) {
            std::cout << item.first << ". " << item.second.label << "\n";
        }
        std::cout << "Choose: ";
        std::cin >> choice;

        if (menuItems.count(choice)) {
            menuItems[choice].action();
        } else {
            std::cout << "You aren't right. Please try again.\n";
        }
    } while (choice != 5);

    return 0;
}

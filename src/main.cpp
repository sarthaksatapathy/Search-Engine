#include "SearchEngine.h"
#include <iostream>

int main() {
    SearchEngine engine;
    engine.loadFromFile("data/documents.csv");
    engine.buildIndex();

    int choice;
    std::string query;

    while (true) {
        std::cout << "\n===== SEARCH ENGINE =====\n";
        std::cout << "1. Search by Keyword\n";
        std::cout << "2. Search by Category\n";
        std::cout << "3. Search by Date\n";
        std::cout << "4. Show All Documents\n";
        std::cout << "5. Exit\n";
        std::cout << "Enter choice: ";

        std::cin >> choice;

        if (choice == 5) {
            std::cout << "Exiting...\n";
            break;
        }

        if (choice == 4) {
            engine.showAllDocuments();
            continue;
        }

        std::cout << "Enter search value: ";
        std::cin >> query;

        switch (choice) {
            case 1:
                engine.searchByKeyword(query);
                break;
            case 2:
                engine.searchByCategory(query);
                break;
            case 3:
                engine.searchByDate(query);
                break;
            default:
                std::cout << "Invalid choice\n";
        }
    }

    return 0;
}

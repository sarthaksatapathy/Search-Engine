#include "SearchEngine.h"
#include <fstream>
#include <sstream>
#include <iostream>

/* ===== Load Data from CSV ===== */
void SearchEngine::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    std::string line;

    if (!file.is_open()) {
        std::cout << "Error opening file!\n";
        return;
    }

    while (getline(file, line)) {
        std::stringstream ss(line);
        Document doc;
        std::string temp;

        getline(ss, temp, ',');
        doc.id = std::stoi(temp);
        getline(ss, doc.title, ',');
        getline(ss, doc.content, ',');
        getline(ss, doc.category, ',');
        getline(ss, doc.date, ',');

        documents.push_back(doc);
    }

    file.close();
}

/* ===== Build Keyword Index ===== */
void SearchEngine::buildIndex() {
    for (int i = 0; i < documents.size(); i++) {
        std::stringstream ss(documents[i].content);
        std::string word;

        while (ss >> word) {
            keywordIndex[word].push_back(i);
        }
    }
}

/* ===== Display All Documents ===== */
void SearchEngine::showAllDocuments() {
    for (const auto& doc : documents) {
        std::cout << doc.id << " | "
                  << doc.title << " | "
                  << doc.category << " | "
                  << doc.date << "\n";
    }
}

/* ===== Search by Keyword ===== */
void SearchEngine::searchByKeyword(const std::string& keyword) {
    if (keywordIndex.count(keyword)) {
        for (int idx : keywordIndex[keyword]) {
            std::cout << documents[idx].title
                      << " | " << documents[idx].category
                      << " | " << documents[idx].date << "\n";
        }
    } else {
        std::cout << "No results found\n";
    }
}

/* ===== Search by Category ===== */
void SearchEngine::searchByCategory(const std::string& category) {
    bool found = false;

    for (const auto& doc : documents) {
        if (doc.category == category) {
            std::cout << doc.title
                      << " | " << doc.date << "\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "No results found\n";
    }
}

/* ===== Search by Date ===== */
void SearchEngine::searchByDate(const std::string& date) {
    bool found = false;

    for (const auto& doc : documents) {
        if (doc.date == date) {
            std::cout << doc.title
                      << " | " << doc.category << "\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "No results found\n";
    }
}

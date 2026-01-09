#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include <string>
#include <vector>
#include <unordered_map>

/* ===== Document Structure ===== */
struct Document {
    int id;
    std::string title;
    std::string content;
    std::string category;
    std::string date; // YYYY-MM-DD
};

/* ===== Search Engine Class ===== */
class SearchEngine {
private:
    std::vector<Document> documents;
    std::unordered_map<std::string, std::vector<int>> keywordIndex;

public:
    void loadFromFile(const std::string& filename);
    void buildIndex();

    void showAllDocuments();

    void searchByKeyword(const std::string& keyword);
    void searchByCategory(const std::string& category);
    void searchByDate(const std::string& date);
};

#endif

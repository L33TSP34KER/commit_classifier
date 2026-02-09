#include "tokenizer.hpp"
#include <algorithm>
#include <functional>
#include <sstream>
#include <string>
#include <vector>
#define FEATURE_SIZE 1000

std::vector<std::string> Tokenizer::parse_document(std::string document) {
    document.erase(std::remove(document.begin(), document.end(), '.'), document.end());
    document.erase(std::remove(document.begin(), document.end(), ','), document.end());
    document.erase(std::remove(document.begin(), document.end(), '!'), document.end());
    document.erase(std::remove(document.begin(), document.end(), '?'), document.end());
    std::vector<std::string> result;
    std::stringstream ss(document);
    std::string word;
    while(std::getline(ss, word, ' ')) {
        result.push_back(word);
    }
    return result;
}

std::vector<UHASH> Tokenizer::vectorize(std::vector<std::string> dataset) {
    std::vector<UHASH> result;
    for (auto i : dataset) {
        result.push_back(std::hash<std::string>{}(i) % 100000);
    }
    return result;
}

std::vector<int> Tokenizer::features(std::vector<UHASH> dataset) {
    std::vector<int> result(FEATURE_SIZE, 0);

    for (auto i : dataset) {
        result[i % FEATURE_SIZE] += 1;
    }
    return result;
}

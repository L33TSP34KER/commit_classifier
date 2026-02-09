#pragma once
#include <string>
#include <vector>

#define UHASH unsigned long long int
#define FEATURE_SIZE 1000

namespace Tokenizer {
    std::vector<std::string> parse_document(std::string document);
    std::vector<unsigned long long int> vectorize(std::vector<std::string> dataset);
    std::vector<int> features(std::vector<UHASH> dataset);
}

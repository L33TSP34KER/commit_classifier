#pragma once

#include "Parser.hpp"
#include "tokenizer.hpp"
#include <vector>
class Model {
public:
    void give_dataset(std::vector<Parser::TrainingExample> dataset);
    float predict(std::string commit_msg);
private:
    std::vector<int> masterGood;
    std::vector<int> masterBad;
    int totalGoodFeatures;
    int totalBadFeatures;
    float priorGood;
    float priorBad;
    int countGood;
    int countBad;
    int TotalExamples;
};

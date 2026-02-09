#include "Model.hpp"
#include "tokenizer.hpp"
#include <string>


void Model::give_dataset(std::vector<Parser::TrainingExample> dataset) {
    std::string masterGoodString;
    std::string masterBadString;

    for (auto i : dataset) {
        if (i.label == "good") {
            masterGoodString += " " + i.message;
            countGood++;
        }
        if (i.label == "bad") {
            masterBadString += " " + i.message;
            countBad++;
        }
    }

    auto goodcleaned = Tokenizer::parse_document(masterGoodString);
    auto goodvector = Tokenizer::vectorize(goodcleaned);
    masterGood = Tokenizer::features(goodvector);

    auto badcleaned = Tokenizer::parse_document(masterBadString);
    auto badvector = Tokenizer::vectorize(badcleaned);
    masterBad = Tokenizer::features(badvector);

    
    for (int i = 0; i < FEATURE_SIZE; i++) {
        totalGoodFeatures += masterGood[i];
        totalBadFeatures += masterBad[i];
    }

    TotalExamples += countBad + countGood;
    priorGood = static_cast<float>(countGood) / static_cast<float>(TotalExamples);
    priorBad = static_cast<float>(countGood) / static_cast<float>(TotalExamples);
}

float Model::predict(std::string commit_msg) {
    auto goodcleaned = Tokenizer::parse_document(commit_msg);
    auto goodvector = Tokenizer::vectorize(goodcleaned);
    auto target_features = Tokenizer::features(goodvector);
    float score = 0;

    for (int i = 0; i < FEATURE_SIZE; i++) {
        if (masterGood[i] != 0) {
            if (masterGood[i] > 0 && target_features[i] > 0) {
                //std::cout << masterGood[i] << std::endl;
                //std::cout << static_cast<float>(target_features[i]) / 100 * static_cast<float>(masterGood[i])  * 100 << std::endl;
                //std::cout << "======" << std::endl;
            }
            score += static_cast<float>(target_features[i]) / 100 * static_cast<float>(masterGood[i])  * 100;
        }
        if (masterBad[i] != 0) {
            if (masterBad[i] > 0 && target_features[i] > 0) {
                //std::cout << masterGood[i] << std::endl;
                //std::cout << static_cast<float>(target_features[i]) / 100 * static_cast<float>(masterGood[i])  * 100 << std::endl;
                //std::cout << "======" << std::endl;
            }
            score -= static_cast<float>(target_features[i]) / 100 * static_cast<float>(masterBad[i])  * 100;

        }
    }
    return score;
}

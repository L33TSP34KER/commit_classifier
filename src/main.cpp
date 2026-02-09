#include "Model.hpp"
#include "Parser.hpp"
#include "tokenizer.hpp"
#include <iostream>
#include <vector>
int main() {
std::vector<unsigned long long int> hashed = Tokenizer::vectorize(Tokenizer::parse_document("fixed stuff + dataset + mgo"));
    for (auto hash : hashed) {
        std::cout << hash << std::endl;
    }

    for (auto feature : Tokenizer::features(hashed)) {
        std::cout << feature;
    }
    std::vector<Parser::TrainingExample> dataset = Parser::loadTrainingData("dataset.csv");

    std::vector<std::vector<int>> X_train;
    std::vector<int> y_train;

    for (const auto& example : dataset) {
        auto tokens = Tokenizer::vectorize(Tokenizer::parse_document(example.message));
        
        std::vector<int> features = Tokenizer::features(tokens);
        X_train.push_back(features);
        
        y_train.push_back(example.label == "good" ? 1 : 0);
    }

    std::cout << std::endl << "=== TEST ==="<< std::endl;
    Model mdl;
    mdl.give_dataset(dataset);

    std::cout << mdl.predict("[FIX] fix piple for better support of linux") << std::endl;
    std::cout << mdl.predict("test") << std::endl;
    std::cout << mdl.predict("[FIX] [FIX] [FIX] [FIX] [FIX] [FIX] [FIX] [FIX] nigga") << std::endl;
}

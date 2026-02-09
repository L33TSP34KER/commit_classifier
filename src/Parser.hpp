#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
namespace Parser {
    struct TrainingExample {
        std::string label;      // "good" or "poor"
        std::string message;    // the commit message
    };

    std::vector<TrainingExample> loadTrainingData(const std::string& filepath);

}

#include "Parser.hpp"
#include <istream>
#include <sstream>
#include <string>

std::vector<Parser::TrainingExample> Parser::loadTrainingData(const std::string& filepath) {
    std::ifstream file(filepath);
    std::string line;
    std::vector<Parser::TrainingExample> result;

    if (file.is_open()) {
        while (getline(file, line)) {
            std::stringstream ss(line);
            std::string status;
            std::string str;
            std::getline(ss, status, ',');
            std::getline(ss, str, ',');
            result.push_back(Parser::TrainingExample {
                    status,
                    str,
                    } );
        }

        file.close();
    }
    return result;
}

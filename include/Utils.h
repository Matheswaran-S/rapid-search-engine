#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

class Utils {
public:
    static std::string toLower(std::string text);

    static std::vector<std::string> tokenize(
        const std::string& text
    );
};

#endif
#include "ConvertLeetSpeak.h"
#include <map>

std::string ConvertLeetSpeak::transform(std::string input, std::vector<OptionValue> values) {
    std::map<char, std::string> lowerCaseLeetMap = {
        {'a', "4"}, {'e', "3"}, {'i', "1"},
        {'o', "0"}, {'s', "5"}, {'t', "7"}
    };

    std::map<char, std::string> upperCaseLeetMap = {
        {'A', "4"}, {'E', "3"}, {'I', "1"},
        {'O', "0"}, {'S', "5"}, {'T', "7"}
    };

    std::string name = get_option_value<std::string>("To/from", values);

    for (std::size_t i = 0; i < input.size(); i++) {
        if (name == "Convert to Leet Speak") {
            if (lowerCaseLeetMap.find(input[i]) != lowerCaseLeetMap.end()) {
                input.replace(i, 1, lowerCaseLeetMap[input[i]]);
            }
            else if (upperCaseLeetMap.find(input[i]) != upperCaseLeetMap.end()) {
                input.replace(i, 1, upperCaseLeetMap[input[i]]);
            }
        }
        else if (name == "Convert from Leet Speak") {
            //Check if character is either the first character or if it's an isolated I to capitazlize it. Proper nouns can go to hell I'm not implementing that.
            if (i == 0 || (input[i] == 'I' && input[i-1] == ' ' && input[i+1] == ' ')) {
                for (const auto& pair : upperCaseLeetMap) {
                    if (input.substr(i, pair.second.length()) == pair.second) {
                        input.replace(i, pair.second.length(), std::string(1, pair.first));
                        break;
                    }
                }
            }
            //Otherwise just check the lower case map.
            else {
                for (const auto& pair : lowerCaseLeetMap) {
                    if (input.substr(i, pair.second.length()) == pair.second) {
                        input.replace(i, pair.second.length(), std::string(1, pair.first));
                        break;
                    }
                }
            }
        }
    }
    return input;
}

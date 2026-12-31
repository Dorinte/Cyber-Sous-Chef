#include "ToMorseCode.h"
#include <map>

std::string ToMorseCode::transform(std::string input, std::vector<OptionValue> values) {
    if (values.size() != 0) {
        throw std::runtime_error("Morse Code does not require any values");
    }

    std::string output = "";
    std::map<char, std::string> morse_map = {
            {'a',  ".-"}, {'b',  "-..."}, {'c',  "-.-."},
            {'d',  "-.."}, {'e',  "."}, {'f',  "..-."},
            {'g', "--."}, {'h',  "...."}, {'i',  ".."},
            {'j',  ".---"}, {'k',  "-.-"}, {'l',  ".-.."},
            {'m',  "--"}, {'n',  "-."}, {'o',  "---"},
            {'p',  ".--."}, {'q',  "--.-"}, {'r',  ".-."},
            {'s',  "..."}, {'t',  "-"}, {'u',  "..-"},
            {'v',  "...-"}, {'w',  ".--"}, {'x',  "-..-"},
            {'y',  "-.--"}, {'z',  "--.."}, {'1',  ".----"},
            {'2',  "..---"}, {'3',  "...--"}, {'4',  "....-"},
            {'5',  "....."}, {'6',  "-...."}, {'7',  "--..."},
            {'8',  "---.."}, {'9',  "----."}, {'0',  "-----"},
            {'.',  ".-.-.-"}, {',',  "--..--"}, {'?',  "..--.."},
            {'\'',  ".----."}, {'/',  "-..-."}, {'(',  "-.--."},
            {')',  "-.--.-"}, {':',  "---..."}, {'=',  "-...-"},
            {'+',  ".-.-."}, {'-',  "-....-"}, {'"',  ".-..-."},
            {'@',  ".--.-."}
        };

    for(int i = 0; i < input.length(); i++){
        //toLowerCase
        if(input[i] >= 'A' && input[i] <= 'Z'){
            input[i] = input[i] - 'A' + 'a';
        }
        output = output + morse_map[input[i]] + " ";
    }
    return output;
}

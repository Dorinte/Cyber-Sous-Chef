#include "FromMorseCode.h"
#include <map>

std::string FromMorseCode::transform(std::string input, std::vector<OptionValue> values) {
    if (values.size() != 0) {
        throw std::runtime_error("Morse Code does not require any values");
    }

    std::string output = "";
    std::map<std::string, char> morse_map = {
            { ".-", 'a'}, { "-...", 'b'}, { "-.-.", 'c'},
            { "-..", 'd'}, { ".", 'e'}, { "..-.", 'f'},
            {"--.", 'g'}, { "....", 'h'}, { "..", 'i'},
            { ".---", 'j'}, { "-.-", 'k'}, { ".-..", 'l'},
            { "--", 'm'}, { "-.", 'n'}, { "---", 'o'},
            { ".--.", 'p'}, { "--.-", 'q'}, { ".-.", 'r'},
            { "...", 's'}, { "-", 't'}, { "..-", 'u'},
            { "...-", 'v'}, { ".--", 'w'}, { "-..-", 'x'},
            { "-.--", 'y'}, { "--..", 'z'}, { ".----", '1'},
            { "..---", '2'}, { "...--", '3'}, { "....-", '4'},
            { ".....", '5'}, { "-....", '6'}, { "--...", '7'},
            { "---..", '8'}, { "----.", '9'}, { "-----", '0'},
            { ".-.-.-", '.'}, { "--..--", ','}, { "..--..", '?'},
            { ".----.", '\''}, { "-..-.", '/'}, { "-.--.", '('},
            { "-.--.-", ')'}, { "---...", ':'}, { "-...-", '='},
            { ".-.-.", '+'}, { "-....-", '-'}, { ".-..-.", '"'},
            { ".--.-.", '@'}
        };

        //.... . .-.. .-.. ---  .-- --- .-. .-.. -..
    int start = -1;
    for(int end = 0; end < input.length(); end++){
        if(start == -1 && (input[end] == '.' || input[end] == '-')){
            start = end;
        }else if(start != -1 && !(input[end] == '.' || input[end] == '-')){
            output = output + morse_map[input.substr(start, end-start)];
            start = -1;
        }
    }
    if(start != -1)
        output = output + morse_map[input.substr(start, input.length() - start)];
    return output;
}

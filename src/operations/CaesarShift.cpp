#include "CaesarShift.h"

std::string CaesarShift::transform(std::string input, std::vector<OptionValue> values) {
    int shift = get_option_value<int>("Shift", values);

    std::string output = "";
    for(int i = 0; i < input.length(); i++){
        if(input[i] >= 'a' && input[i] <= 'z'){
            output = output + (char)((input[i] - 'a' + shift) % 26 + 'a');
        }else if(input[i] >= 'A' && input[i] <= 'Z'){
            output = output + (char)((input[i] - 'A' + shift) % 26 + 'A');
        }else{
            output += input[i];
        }
    }
    return output;
}

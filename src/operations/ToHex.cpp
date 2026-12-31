#include "ToHex.h"
#include <string>

std::string ToHexOperation::transform(std::string input, std::vector<OptionValue> values) {
    std::string Deliminator = get_option_value<std::string>("Deliminator", values);

    std::string output = "";
    for(int i = input.length() - 1; i >= 0; i--){
        int charNum = 0;
        char charChar = input[i];
        if(charChar >= '0' && charChar <= '9'){
            charNum = charChar - '0';
        }else if(charChar >= 'a' && charChar <= 'f'){
            charNum = charChar - 'a' + 10;
        }else if(charChar >= 'A' && charChar <= 'F'){
            charNum = charChar - 'A' + 10;
        }else{ continue; }
        if(i-- == 0){
            output = ((char) charNum) + output;
            continue;
        }else{
            charChar = input[i];
        }
        if(charChar >= '0' && charChar <= '9'){
            charNum += (charChar - '0') * 16;
        }else if(charChar >= 'a' && charChar <= 'f'){
            charNum += (charChar - 'a' + 10) * 16;
        }else if(charChar >= 'A' && charChar <= 'F'){
            charNum += (charChar - 'A' + 10) * 16;
        }
        output = ((char) charNum) + Deliminator + output;
    }
    return output;
};

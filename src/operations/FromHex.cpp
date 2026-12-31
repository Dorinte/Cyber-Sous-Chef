#include "FromHex.h"

std::string FromHexOperation::transform(std::string input, std::vector<OptionValue> values) {
    if (values.size() != 0){
        throw std::runtime_error("From Hex Operation requires 0 values");
    }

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
        // cout << charNum << "\n";
        output = ((char) charNum) + output;
    }
    return output;
}

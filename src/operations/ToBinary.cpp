#include "ToBinary.h"
#include <string>

std::string ToBinaryOperation::transform(std::string input, std::vector<OptionValue> values) {
    std::string Deliminator = get_option_value<std::string>("Deliminator", values);

    std::string output = "";
    for(int i = 0; i < input.length(); i++){
        unsigned int charNum = (unsigned int) input[i];
        for(int j = 0; j < 8; j++){
            if(charNum % 2 == 0){
                output.insert(i*8, 1, '0');
            }else{
                output.insert(i*8, 1, '1');
            }
            charNum = charNum/2;
        }
        if(i != 0){
            output = output + Deliminator;
        }
    }
    return output;
}

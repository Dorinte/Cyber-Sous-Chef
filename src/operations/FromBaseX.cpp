#include "FromBaseX.h"

std::string FromBaseX::transform(std::string input, std::vector<OptionValue> values) {
    int base = get_option_value<int>("Base", values);

    std::string output = "";
    long long outputNum = 0;
    int power = 0;

    for(int i = input.length(); i >= 0; i--){
        char inputI = input[i];
        if(inputI - '0' >= 0 && inputI - '0' < 10 && inputI - '0' < base){
            outputNum += (inputI - '0') * lPow(base, power);
        } else if (inputI - 'a' >= 0 && inputI - 'a' + 10 < base){
            outputNum += (inputI - 'a' + 10) * lPow(base, power);
        } else if (inputI - 'A' >= 0 && inputI - 'A' + 10 < base){
            outputNum += (inputI - 'A' + 10) * lPow(base, power);
        } else {
            while(outputNum > 0){
                output = (char)(outputNum %256) + output;
                outputNum = outputNum / 256;
            }
            power = 0;
            continue;
        }
        power++;
    }
    while(outputNum > 0){
        output = (char)(outputNum %256) + output;
        outputNum = outputNum / 256;
    }

    return output;
}

long long FromBaseX::lPow(int base, int power){
    long long result = 1;
    for(int i = 0; i < power; i++){
        result *= base;
    }
    return result;
}

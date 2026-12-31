#include "ToBaseX.h"

std::string ToBaseX::transform(std::string input, std::vector<OptionValue> values) {
    int base = get_option_value<int>("Base", values);
    if (base < 2) {
        //base 0 makes the modulo and divide blow up, and base 1 never shrinks inputNum, so bail out
        throw std::runtime_error("To BaseX needs a base of 2 or more");
    }

    std::string output = "";
    long long inputNum = 0;
    for(int i = input.length() - 1; i >= 0; i--){
        inputNum += (unsigned int) input[i] * lPow(256, (input.length() - 1 - i));
    }

    while(inputNum != 0){
        int smallestDigit = inputNum % base;
        if(smallestDigit < 10){
            output = (char)(smallestDigit + '0') + output;
        }else{
            output = (char)(smallestDigit - 10 + 'A') + output;
        }
        inputNum = inputNum / base;
    }
    return output;
}

long long ToBaseX::lPow(int base, int power){
    long long result = 1;
    for(int i = 0; i < power; i++){
        result *= base;
    }
    return result;
}

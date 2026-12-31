#include "FromBinary.h"
#include <bitset>

std::string FromBinaryOperation::transform(std::string input, std::vector<OptionValue> values) {
    if (values.size() != 0){
        throw std::runtime_error("From Hex Operation requires 0 values");
    }
    std::string output = "";
    std::string bitString = "";

    auto flushByte = [&]() {
        //"1" and "0" to 1 and 0
        std::bitset<8> bitChar(bitString);
        output = (char)(bitChar.to_ulong()) + output;
        bitString = "";
    };

    //works backwards so a 10 bit string gets split 2-8 instead of 8-2
    for (int i = input.length() - 1; i >= 0; i--) {
        //filters out anything not 1 or 0
        if (input[i] != '0' && input[i] != '1') {
            if (!bitString.empty()) {
                flushByte();
            }
            continue;
        }
        bitString = (input[i] + bitString);
        //8 bits is a full byte, so flush right away or the 9th bit gets eaten
        if (bitString.length() == 8) {
            flushByte();
        }
    }
    if (!bitString.empty()) {
        flushByte();
    }
    return output;
}

#include "URLDecode.h"
#include <map>

std::string URLDecode::transform(std::string input, std::vector<OptionValue> values) {
    std::map<std::string, char> url_decode_map = {
        {"%20", ' '}, {"%22", '"'}, {"%25", '%'},
        {"%3C", '<'}, {"%3E", '>'}, {"%5B", '['},
        {"%5C", '\\'}, {"%5D", ']'}, {"%5E", '^'},
        {"%60", '`'}, {"%7B", '{'}, {"%7C", '|'},
        {"%7D", '}'}, {"%2E", '.'}, {"%21", '!'},
        {"%23", '#'}, {"%24", '$'}, {"%26", '&'},
        {"%27", '\''}, {"%28", '('}, {"%29", ')'},
        {"%2A", '*'}, {"%2B", '+'}, {"%2C", ','},
        {"%2F", '/'}, {"%3A", ':'}, {"%3B", ';'},
        {"%3D", '='}, {"%3F", '?'}, {"%40", '@'},
        {"%7E", '~'}
    };
    //Checks if option value is true and replaces + w/ space.
    if (!values.empty() && std::holds_alternative<bool>(values[0]) && std::get<bool>(values[0])) {
        for (std::size_t i = 0; i < input.size(); i++) {
            if (input[i] == '+' && i + 1 < input.size()) {
                input.replace(i, 1, " ");
            }
        }
    }
    //Same thing as encode just backwards
    for (std::size_t i = 0; i < input.size(); i++) {
        if (input[i] == '%' && i + 2 < input.size()) {
            std::string code = input.substr(i, 3);
            if (url_decode_map.find(code) != url_decode_map.end()) {
                input.replace(i, 3, std::string(1, url_decode_map[code]));
            }
        }
    }
    return input;
}

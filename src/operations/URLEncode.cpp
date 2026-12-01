#include "URLEncode.h"
#include <map>

std::string URLEncode::transform(std::string input, std::vector<OptionValue> values) {
    std::map<char, std::string> url_encode_map = {
        {' ',  "%20"}, {'"',  "%22"}, {'%',  "%25"},
        {'<',  "%3C"}, {'>',  "%3E"}, {'[',  "%5B"},
        {'\\', "%5C"}, {']',  "%5D"}, {'^',  "%5E"},
        {'`',  "%60"}, {'{',  "%7B"}, {'|',  "%7C"},
        {'}',  "%7D"}, {'.',  "%2E"}
    };

    std::map<char, std::string> url_encode_map_all = {
        {' ',  "%20"}, {'"',  "%22"}, {'#',  "%23"},
        {'$',  "%24"}, {'%',  "%25"}, {'&',  "%26"},
        {'\'', "%27"}, {'(',  "%28"}, {')',  "%29"},
        {'*',  "%2A"}, {'+',  "%2B"}, {',',  "%2C"},
        {'/',  "%2F"}, {':',  "%3A"}, {';',  "%3B"},
        {'<',  "%3C"}, {'=',  "%3D"}, {'>',  "%3E"},
        {'?',  "%3F"}, {'@',  "%40"}, {'[',  "%5B"},
        {'\\', "%5C"}, {']',  "%5D"}, {'^',  "%5E"},
        {'`',  "%60"}, {'{',  "%7B"}, {'|',  "%7C"},
        {'}',  "%7D"}, {'!',  "%21"}, {'~',  "%7E"}
    };
    //Checks if option is true and replaces using extended map. Otherwise just uses the normal one.
    if (!values.empty() && std::holds_alternative<bool>(values[0]) && std::get<bool>(values[0])) {
        for (std::size_t i = 0; i < input.size(); i++) {
            if (url_encode_map_all.find(input[i]) != url_encode_map_all.end()) {
                input.replace(i, 1, url_encode_map_all[input[i]]);
            }
        }
    }
    else {
        for (std::size_t i = 0; i < input.size(); i++) {
            if (url_encode_map.find(input[i]) != url_encode_map.end()) {
                input.replace(i, 1, url_encode_map[input[i]]);
            }
        }
    }
    return input;
}

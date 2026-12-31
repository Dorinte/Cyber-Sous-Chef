#include "DefangURL.h"
#include <string>

std::string DefangURL::transform(std::string input, std::vector<OptionValue> values) {
    bool escape_dots = get_option_value<bool>("Escape dots", values);
    bool escape_http = get_option_value<bool>("Escape http", values);
    bool escape_slash = get_option_value<bool>("Escape ://", values);


    if (escape_dots) {
        // Setting host start after "://"
        std::size_t start = input.find("://");
        start = (start == std::string::npos) ? 0 : start + 3; //Sidenote, ternary conditionals are cool as hell

        // Setting end of host at first path, query, fragment, port, or whatever 
        std::size_t end = input.find_first_of("/?# \t\r\n:", start);
        if (end == std::string::npos) end = input.size();

        std::string host;
        for (std::size_t i = start; i < end; i++) {
            if (input[i] == '.') host += "[.]";
            else host += input[i];
        }
        input.replace(start, end - start, host);
    }

    if (escape_http) {
        std::string target = "http";
        std::string replacement = "hxxp";
        size_t index = input.find(target);

        if (index != std::string::npos) {
            input.replace(index, target.length(), replacement);
        }
    }

    if (escape_slash) {
        std::string target = "://";
        std::string replacement = "[://]";
        size_t index = input.find(target);

        if (index != std::string::npos) {
            input.replace(index, target.length(), replacement);
        }
    }
    return input;
}

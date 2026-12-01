#include "FangURL.h"
#include <string>

std::string FangURL::transform(std::string input, std::vector<OptionValue> values) {
    bool restore_dots = get_option_value<bool>("Restore [.]", values);
    bool restore_http = get_option_value<bool>("Restore hxxp", values);
    bool restore_slash = get_option_value<bool>("Restore ://", values);


    if (restore_dots) {
        std::string target = "[.]";
        std::string replacement = ".";
        size_t index = input.find(target);

        for (int i = 0; i < input.length(); i++) {
            if (index != std::string::npos) {
                input.replace(index, target.length(), replacement);
                index = input.find(target);
            }
            continue;
        }
    }

    if (restore_http) {
        std::string target = "hxxp";
        std::string replacement = "http";
        size_t index = input.find(target);

        if (index != std::string::npos) {
            input.replace(index, target.length(), replacement);
        }
    }

    if (restore_slash) {
        std::string target = "[://]";
        std::string replacement = "://";
        size_t index = input.find(target);

        if (index != std::string::npos) {
            input.replace(index, target.length(), replacement);
        }
    }
    return input;
}

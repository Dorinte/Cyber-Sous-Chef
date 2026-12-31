#pragma once
#include "Operation.h"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <map>
#include <random>
#include <regex>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Numberwang : public Operation {
    public:
        std::string get_name() const override {
            return "Numberwang";
        }

        std::string get_category() const override {
            return "Fun";
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;
};

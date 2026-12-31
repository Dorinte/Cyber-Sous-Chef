#pragma once
#include "Operation.h"

class RailFenceCipher : public Operation {
    protected:
        std::string encode_rail_fence(const std::string& input, int key, int offset) {
            std::size_t cycle = static_cast<std::size_t>(key - 1) * 2;
            std::vector<std::string> rows(key);
            for (std::size_t i = 0; i < input.size(); i++) {
                std::size_t phase = (i + static_cast<std::size_t>(offset)) % cycle;
                std::size_t distance = phase > static_cast<std::size_t>(key - 1)
                    ? phase - static_cast<std::size_t>(key - 1)
                    : static_cast<std::size_t>(key - 1) - phase;
                std::size_t rail = static_cast<std::size_t>(key - 1) - distance;
                rows[rail] += input[i];
            }

            std::string output;
            for (const std::string& row : rows) {
                output += row;
            }
            return output;
        }

        std::string decode_rail_fence(const std::string& input, int key, int offset) {
            std::size_t cycle = static_cast<std::size_t>(key - 1) * 2;
            std::vector<int> rail_indices(input.size());
            std::vector<std::size_t> rail_lengths(key, 0);
            for (std::size_t i = 0; i < input.size(); i++) {
                std::size_t phase = (i + static_cast<std::size_t>(offset)) % cycle;
                std::size_t distance = phase > static_cast<std::size_t>(key - 1)
                    ? phase - static_cast<std::size_t>(key - 1)
                    : static_cast<std::size_t>(key - 1) - phase;
                rail_indices[i] = key - 1 - static_cast<int>(distance);
                ++rail_lengths[rail_indices[i]];
            }

            std::vector<std::size_t> rail_positions(key, 0);
            for (int rail = 1; rail < key; rail++) {
                rail_positions[rail] = rail_positions[rail - 1] + rail_lengths[rail - 1];
            }

            std::string output;
            output.resize(input.size());
            for (std::size_t i = 0; i < input.size(); i++) {
                int rail = rail_indices[i];
                output[i] = input[rail_positions[rail]++];
            }
            return output;
        }
};

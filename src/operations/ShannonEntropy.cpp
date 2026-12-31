#include "ShannonEntropy.h"
#include "StatisticsHelper.h"
#include <cmath>
#include <iomanip>

std::string ShannonEntropy::transform(std::string input, std::vector<OptionValue> values) {
            std::string visualisation = get_option_value<std::string>("Visualisation", values);
            static const std::vector<std::string> visualisations = {
                "Shannon scale", "Histogram (Bar)", "Histogram (Line)", "Curve", "Image"
            };
            if (std::find(visualisations.begin(), visualisations.end(), visualisation) == visualisations.end()) {
                throw std::invalid_argument("Unsupported entropy visualisation: " + visualisation);
            }

            std::vector<std::size_t> frequencies(256, 0);
            for (unsigned char c : input) {
                ++frequencies[c];
            }

            double entropy = 0.0;
            std::size_t maximum_frequency = 0;
            for (std::size_t count : frequencies) {
                if (count == 0) {
                    continue;
                }
                double probability = static_cast<double>(count) / input.size();
                entropy -= probability * std::log2(probability);
                if (count > maximum_frequency) {
                    maximum_frequency = count;
                }
            }

            if (visualisation == "Shannon scale") {
                return StatisticsHelper::format_number(entropy);
            }

            std::ostringstream output;
            if (visualisation == "Histogram (Bar)") {
                for (std::size_t value = 0; value < frequencies.size(); value++) {
                    if (frequencies[value] == 0) {
                        continue;
                    }

                    output << std::hex << std::uppercase << std::setfill('0') << std::setw(2) << value
                           << " | ";
                    std::size_t bars = frequencies[value] * 40 / maximum_frequency;
                    for (std::size_t i = 0; i < bars; i++) {
                        output << '#';
                    }
                    output << " " << StatisticsHelper::format_number(
                        static_cast<double>(frequencies[value]) / input.size()) << "\n";
                }
                return output.str();
            }

            if (visualisation == "Histogram (Line)") {
                for (std::size_t value = 0; value < frequencies.size(); value++) {
                    if (frequencies[value] == 0) {
                        continue;
                    }
                    output << std::hex << std::uppercase << std::setfill('0') << std::setw(2) << value
                           << ": " << StatisticsHelper::format_number(
                               static_cast<double>(frequencies[value]) / input.size()) << "\n";
                }
                return output.str();
            }

            std::size_t block_size = input.size() < 256 ? 8 : 256;
            std::vector<double> scanning_entropy;
            for (std::size_t start = 0; start < input.size(); start += block_size) {
                std::vector<std::size_t> block_frequencies(256, 0);
                std::size_t end = start + block_size < input.size()
                    ? start + block_size
                    : input.size();
                for (std::size_t i = start; i < end; i++) {
                    ++block_frequencies[static_cast<unsigned char>(input[i])];
                }

                double block_entropy = 0.0;
                for (std::size_t count : block_frequencies) {
                    if (count == 0) {
                        continue;
                    }
                    double probability = static_cast<double>(count) / (end - start);
                    block_entropy -= probability * std::log2(probability);
                }
                scanning_entropy.push_back(block_entropy);
            }

            if (visualisation == "Curve") {
                for (std::size_t i = 0; i < scanning_entropy.size(); i++) {
                    output << i << ": " << StatisticsHelper::format_number(scanning_entropy[i]) << "\n";
                }
                return output.str();
            }

            static const std::string shades = " .:-=+*#%@";
            for (std::size_t i = 0; i < scanning_entropy.size(); i++) {
                std::size_t shade = static_cast<std::size_t>(scanning_entropy[i] * shades.size() / 8.0);
                if (shade >= shades.size()) {
                    shade = shades.size() - 1;
                }
                output << shades[shade];
                if ((i + 1) % 100 == 0 && i + 1 < scanning_entropy.size()) {
                    output << "\n";
                }
            }
            return output.str();
        }

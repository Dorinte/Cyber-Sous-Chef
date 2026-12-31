#include "CRC32.h"
#include <cstdint>
#include <iomanip>

std::string CRC32::transform(std::string input, std::vector<OptionValue> values) {
            std::string algorithm = get_option_value<std::string>("Algorithm", values);
            if (algorithm != "CRC-32") {
                throw std::invalid_argument("Only the CRC-32 algorithm is supported");
            }

            uint32_t crc = 0xFFFFFFFFu;
            for (unsigned char byte : input) {
                crc ^= byte;
                for (int i = 0; i < 8; i++) {
                    crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
                }
            }
            crc ^= 0xFFFFFFFFu;

            std::ostringstream output;
            output << std::hex << std::nouppercase << std::setfill('0') << std::setw(8) << crc;
            return output.str();
        }

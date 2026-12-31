#include "AESEncrypt.h"

std::string AESEncrypt::transform(std::string input, std::vector<OptionValue> values) {
            std::string keyText    = get_option_value<std::string>("Key", values);
            std::string keyFormat  = get_option_value<std::string>("Key format", values);
            std::string ivText     = get_option_value<std::string>("IV", values);
            std::string ivFormat   = get_option_value<std::string>("IV format", values);
            std::string modeOption = get_option_value<std::string>("Mode", values);
            std::string inputType  = get_option_value<std::string>("Input", values);
            std::string outputType = get_option_value<std::string>("Output", values);
            std::string aadText    = get_option_value<std::string>("Additional Authenticated Data", values);
            std::string aadFormat  = get_option_value<std::string>("AAD format", values);
            std::string includeIV  = get_option_value<std::string>("Include IV in output", values);

            static const std::vector<std::string> modes = {
                "CBC", "CFB", "OFB", "CTR", "GCM", "ECB", "CBC/NoPadding", "ECB/NoPadding"
            };
            if (std::find(modes.begin(), modes.end(), modeOption) == modes.end()) {
                throw std::runtime_error("Invalid mode selected.");
            }
            if (inputType != "Raw" && inputType != "Hex") throw std::runtime_error("Invalid input type selected.");
            if (outputType != "Raw" && outputType != "Hex") throw std::runtime_error("Invalid output type selected.");
            if (includeIV != "Off" && includeIV != "Prepend" && includeIV != "Append") {
                throw std::runtime_error("Invalid \"Include IV in output\" selected.");
            }

            std::string mode = modeOption.substr(0, modeOption.find('/'));
            bool noPadding = modeOption.size() >= 9 && modeOption.compare(modeOption.size() - 9, 9, "NoPadding") == 0;

            std::vector<unsigned char> key = to_bytes(keyText, keyFormat);
            std::vector<unsigned char> iv  = to_bytes(ivText, ivFormat);
            std::vector<unsigned char> aad = to_bytes(aadText, aadFormat);

            if (key.size() != 16 && key.size() != 24 && key.size() != 32) {
                return "Error: Invalid key length: " + std::to_string(key.size()) + " bytes\n\n"
                       "The following algorithms will be used based on the size of the key:\n"
                       "  16 bytes = AES-128\n"
                       "  24 bytes = AES-192\n"
                       "  32 bytes = AES-256";
            }

            // An empty IV defaults to 16 null bytes. Every mode except GCM needs exactly 16.
            if (iv.empty()) iv.assign(16, 0);
            if (mode != "GCM" && mode != "ECB" && iv.size() != 16) {
                return "Error: Invalid IV length: " + std::to_string(iv.size()) + " bytes (must be 16)";
            }

            std::vector<unsigned char> data = to_bytes(input, inputType);

            if (noPadding && data.size() % 16 != 0) {
                return "Error: Input length must be a multiple of 16 bytes for NoPadding modes.";
            }

            AESContext ctx;
            aes_init(ctx, key);

            std::vector<unsigned char> out;
            std::vector<unsigned char> tag;

            if (mode == "ECB" || mode == "CBC") {
                if (!noPadding) {
                    unsigned char pad = static_cast<unsigned char>(16 - data.size() % 16);
                    data.insert(data.end(), pad, pad);
                }
                unsigned char prev[16];
                std::copy(iv.begin(), iv.begin() + 16, prev);

                for (std::size_t off = 0; off < data.size(); off += 16) {
                    unsigned char block[16], enc[16];
                    std::copy(data.begin() + off, data.begin() + off + 16, block);
                    if (mode == "CBC") {
                        for (int i = 0; i < 16; i++) block[i] ^= prev[i];
                    }
                    aes_encrypt_block(ctx, block, enc);
                    out.insert(out.end(), enc, enc + 16);
                    std::copy(enc, enc + 16, prev);
                }
            } else if (mode == "CFB") {
                unsigned char prev[16], ks[16];
                std::copy(iv.begin(), iv.begin() + 16, prev);
                for (std::size_t off = 0; off < data.size(); off += 16) {
                    std::size_t n = std::min<std::size_t>(16, data.size() - off);
                    aes_encrypt_block(ctx, prev, ks);
                    unsigned char cipherBlock[16];
                    for (std::size_t i = 0; i < n; i++) {
                        cipherBlock[i] = data[off + i] ^ ks[i];
                        out.push_back(cipherBlock[i]);
                    }
                    if (n == 16) std::copy(cipherBlock, cipherBlock + 16, prev);
                }
            } else if (mode == "OFB") {
                unsigned char prev[16], ks[16];
                std::copy(iv.begin(), iv.begin() + 16, prev);
                for (std::size_t off = 0; off < data.size(); off += 16) {
                    std::size_t n = std::min<std::size_t>(16, data.size() - off);
                    aes_encrypt_block(ctx, prev, ks);
                    std::copy(ks, ks + 16, prev);
                    for (std::size_t i = 0; i < n; i++) out.push_back(data[off + i] ^ ks[i]);
                }
            } else if (mode == "CTR") {
                unsigned char counter[16];
                std::copy(iv.begin(), iv.begin() + 16, counter);
                ctr_crypt(ctx, counter, data, out);
            } else {   // GCM
                gcm_encrypt(ctx, iv, aad, data, out, tag);
            }

            if (includeIV == "Prepend") {
                out.insert(out.begin(), iv.begin(), iv.end());
            } else if (includeIV == "Append") {
                out.insert(out.end(), iv.begin(), iv.end());
            }

            std::string result;
            if (outputType == "Hex") {
                result = bytes_to_hex(out);
                if (mode == "GCM") result += "\n\nTag: " + bytes_to_hex(tag);
            } else {
                result.assign(out.begin(), out.end());
                if (mode == "GCM") result += "\n\nTag: " + std::string(tag.begin(), tag.end());
            }
            return result;
        }

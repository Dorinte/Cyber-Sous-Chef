#include "AESDecrypt.h"

std::string AESDecrypt::transform(std::string input, std::vector<OptionValue> values) {
            std::string keyText     = get_option_value<std::string>("Key", values);
            std::string keyFormat   = get_option_value<std::string>("Key format", values);
            std::string ivText      = get_option_value<std::string>("IV", values);
            std::string ivFormat    = get_option_value<std::string>("IV format", values);
            int ivLength            = get_option_value<int>("IV Length", values);
            std::string modeOption  = get_option_value<std::string>("Mode", values);
            std::string inputType   = get_option_value<std::string>("Input", values);
            std::string outputType  = get_option_value<std::string>("Output", values);
            std::string tagText     = get_option_value<std::string>("GCM Tag", values);
            std::string tagFormat   = get_option_value<std::string>("GCM Tag format", values);
            std::string aadText     = get_option_value<std::string>("Additional Authenticated Data", values);
            std::string aadFormat   = get_option_value<std::string>("AAD format", values);
            std::string ivFromInput = get_option_value<std::string>("IV from input", values);

            static const std::vector<std::string> modes = {
                "CBC", "CFB", "OFB", "CTR", "GCM", "ECB", "CBC/NoPadding", "ECB/NoPadding"
            };
            if (std::find(modes.begin(), modes.end(), modeOption) == modes.end()) {
                throw std::runtime_error("Invalid mode selected.");
            }
            if (inputType != "Raw" && inputType != "Hex") throw std::runtime_error("Invalid input type selected.");
            if (outputType != "Raw" && outputType != "Hex") throw std::runtime_error("Invalid output type selected.");
            if (ivFromInput != "Off" && ivFromInput != "From start" && ivFromInput != "From end") {
                throw std::runtime_error("Invalid \"IV from input\" selected.");
            }

            std::string mode = modeOption.substr(0, modeOption.find('/'));
            bool noPadding = modeOption.size() >= 9 && modeOption.compare(modeOption.size() - 9, 9, "NoPadding") == 0;

            std::vector<unsigned char> key = to_bytes(keyText, keyFormat);
            std::vector<unsigned char> tag = to_bytes(tagText, tagFormat);
            std::vector<unsigned char> aad = to_bytes(aadText, aadFormat);

            if (key.size() != 16 && key.size() != 24 && key.size() != 32) {
                return "Error: Invalid key length: " + std::to_string(key.size()) + " bytes\n\n"
                       "The following algorithms will be used based on the size of the key:\n"
                       "  16 bytes = AES-128\n"
                       "  24 bytes = AES-192\n"
                       "  32 bytes = AES-256";
            }

            std::vector<unsigned char> data = to_bytes(input, inputType);

            // The IV either comes from the IV option or is cut off the start/end of input
            std::vector<unsigned char> iv;
            if (ivFromInput != "Off") {
                if (ivLength < 0) return "Error: Invalid IV length: " + std::to_string(ivLength);
                std::size_t n = static_cast<std::size_t>(ivLength);
                if (data.size() <= n) {
                    return "Error: Input is too short to contain an IV of " + std::to_string(n) + " bytes.";
                }
                if (ivFromInput == "From start") {
                    iv.assign(data.begin(), data.begin() + n);
                    data.erase(data.begin(), data.begin() + n);
                } else {
                    iv.assign(data.end() - n, data.end());
                    data.resize(data.size() - n);
                }
            } else {
                iv = to_bytes(ivText, ivFormat);
            }

            // An empty IV defaults to 16 null bytes
            if (iv.empty()) iv.assign(16, 0);
            if (mode != "GCM" && mode != "ECB" && iv.size() != 16) {
                return "Error: Invalid IV length: " + std::to_string(iv.size()) + " bytes (must be 16)";
            }

            const std::string failure = "Error: Unable to decrypt input with these parameters.";

            AESContext ctx;
            aes_init(ctx, key);

            std::vector<unsigned char> out;

            if (mode == "ECB" || mode == "CBC") {
                if (data.size() % 16 != 0) return failure;

                unsigned char prev[16];
                std::copy(iv.begin(), iv.begin() + 16, prev);
                for (std::size_t off = 0; off < data.size(); off += 16) {
                    unsigned char block[16], dec[16];
                    std::copy(data.begin() + off, data.begin() + off + 16, block);
                    aes_decrypt_block(ctx, block, dec);
                    if (mode == "CBC") {
                        for (int i = 0; i < 16; i++) dec[i] ^= prev[i];
                    }
                    out.insert(out.end(), dec, dec + 16);
                    std::copy(block, block + 16, prev);
                }

                // Remove and check the padding
                if (!noPadding) {
                    if (out.empty()) return failure;
                    unsigned char pad = out.back();
                    if (pad < 1 || pad > 16 || pad > out.size()) return failure;
                    for (std::size_t i = out.size() - pad; i < out.size(); i++) {
                        if (out[i] != pad) return failure;
                    }
                    out.resize(out.size() - pad);
                }
            } else if (mode == "CFB") {
                unsigned char prev[16], ks[16];
                std::copy(iv.begin(), iv.begin() + 16, prev);
                for (std::size_t off = 0; off < data.size(); off += 16) {
                    std::size_t n = std::min<std::size_t>(16, data.size() - off);
                    aes_encrypt_block(ctx, prev, ks);   
                    for (std::size_t i = 0; i < n; i++) out.push_back(static_cast<unsigned char>(data[off + i] ^ ks[i]));
                    if (n == 16) std::copy(data.begin() + off, data.begin() + off + 16, prev);
                }
            } else if (mode == "OFB") {
                unsigned char prev[16], ks[16];
                std::copy(iv.begin(), iv.begin() + 16, prev);
                for (std::size_t off = 0; off < data.size(); off += 16) {
                    std::size_t n = std::min<std::size_t>(16, data.size() - off);
                    aes_encrypt_block(ctx, prev, ks);
                    std::copy(ks, ks + 16, prev);
                    for (std::size_t i = 0; i < n; i++) out.push_back(static_cast<unsigned char>(data[off + i] ^ ks[i]));
                }
            } else if (mode == "CTR") {
                unsigned char counter[16];
                std::copy(iv.begin(), iv.begin() + 16, counter);
                ctr_crypt(ctx, counter, data, out); 
            } else {   // GCM
                if (tag.size() < 4 || tag.size() > 16) {
                    return "Error: Invalid GCM tag length: " + std::to_string(tag.size()) + " bytes (expected 16)";
                }

                // CTR is its own inverse, so the first pass decrypts. Encrypting that result again reproduces the original ciphertext
                std::vector<unsigned char> ignoredTag, ciphertextAgain, expectedTag;
                gcm_encrypt(ctx, iv, aad, data, out, ignoredTag);
                gcm_encrypt(ctx, iv, aad, out, ciphertextAgain, expectedTag);

                unsigned char diff = 0;
                for (std::size_t i = 0; i < tag.size(); i++) diff |= static_cast<unsigned char>(tag[i] ^ expectedTag[i]);
                if (diff != 0) return failure;
            }

            if (outputType == "Hex") return bytes_to_hex(out);
            return std::string(out.begin(), out.end());
        }

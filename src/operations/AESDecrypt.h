#pragma once
#include "AESEncrypt.h"

class AESDecrypt : public AESEncrypt {
    public:
        std::string get_category() const override {
            return "Ciphers";
        }

        std::string get_name() const override {
            return "AES Decrypt";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Key", std::string("")},
                {"Key format", std::string("Hex")},
                {"IV", std::string("")},
                {"IV format", std::string("Hex")},
                {"IV Length", 16},
                {"Mode", std::string("CBC")},
                {"Input", std::string("Hex")},
                {"Output", std::string("Raw")},
                {"GCM Tag", std::string("")},
                {"GCM Tag format", std::string("Hex")},
                {"Additional Authenticated Data", std::string("")},
                {"AAD format", std::string("Hex")},
                {"IV from input", std::string("Off")}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;

    protected:
        static unsigned char gmul(unsigned char a, unsigned char b) {
            unsigned char p = 0;
            for (int i = 0; i < 8; i++) {
                if (b & 1) p ^= a;
                a = xtime(a);
                b >>= 1;
            }
            return p;
        }

        // The inverse S-box just reversing the forward S-box
        static const unsigned char* inv_sbox() {
            static unsigned char table[256];
            static bool ready = false;
            if (!ready) {
                const unsigned char* S = sbox();
                for (int i = 0; i < 256; i++) table[S[i]] = static_cast<unsigned char>(i);
                ready = true;
            }
            return table;
        }

        static void aes_decrypt_block(const AESContext& ctx, const unsigned char in[16], unsigned char out[16]) {
            const unsigned char* IS = inv_sbox();
            unsigned char s[16];
            for (int i = 0; i < 16; i++) s[i] = static_cast<unsigned char>(in[i] ^ ctx.rk[16 * ctx.rounds + i]);

            for (int round = ctx.rounds - 1; round >= 0; round--) {
                unsigned char t[16];                                               
                for (int c = 0; c < 4; c++)
                    for (int r = 0; r < 4; r++)
                        t[4 * ((c + r) % 4) + r] = s[4 * c + r];
                for (int i = 0; i < 16; i++) s[i] = IS[t[i]];                      
                for (int i = 0; i < 16; i++) s[i] ^= ctx.rk[16 * round + i];       

                if (round != 0) {                                                  
                    for (int c = 0; c < 4; c++) {
                        unsigned char a0 = s[4 * c], a1 = s[4 * c + 1], a2 = s[4 * c + 2], a3 = s[4 * c + 3];
                        s[4 * c]     = static_cast<unsigned char>(gmul(a0, 14) ^ gmul(a1, 11) ^ gmul(a2, 13) ^ gmul(a3, 9));
                        s[4 * c + 1] = static_cast<unsigned char>(gmul(a0, 9)  ^ gmul(a1, 14) ^ gmul(a2, 11) ^ gmul(a3, 13));
                        s[4 * c + 2] = static_cast<unsigned char>(gmul(a0, 13) ^ gmul(a1, 9)  ^ gmul(a2, 14) ^ gmul(a3, 11));
                        s[4 * c + 3] = static_cast<unsigned char>(gmul(a0, 11) ^ gmul(a1, 13) ^ gmul(a2, 9)  ^ gmul(a3, 14));
                    }
                }
            }
            std::copy(s, s + 16, out);
        }
};

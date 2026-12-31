#pragma once
#include "Operation.h"
#include <cstdio>

class AESEncrypt : public Operation {
    public:
        std::string get_category() const override {
            return "Ciphers";
        }

        std::string get_name() const override {
            return "AES Encrypt";
        }

        std::vector<Option> get_options() const override {
            return std::vector<Option> {
                {"Key", std::string("5468617473206d79204b756e67204675")},
                {"Key format", std::string("Hex")},
                {"IV", std::string("")},
                {"IV format", std::string("Hex")},
                {"Mode", std::string("CBC")},
                {"Input", std::string("Raw")},
                {"Output", std::string("Hex")},
                {"Additional Authenticated Data", std::string("")},
                {"AAD format", std::string("Hex")},
                {"Include IV in output", std::string("Off")}
            };
        }

        std::string transform(std::string input, std::vector<OptionValue> values) override;

    protected:
        // Text -> bytes

        static std::vector<unsigned char> to_bytes(const std::string& text, const std::string& format) {
            if (format == "Hex")    return hex_to_bytes(text);
            if (format == "Base64") return base64_to_bytes(text);
            if (format == "Latin1") return latin1_to_bytes(text);
            if (format == "UTF8" || format == "Raw") {
                return std::vector<unsigned char>(text.begin(), text.end());
            }
            throw std::runtime_error("Invalid format selected: " + format);
        }

        static std::vector<unsigned char> hex_to_bytes(const std::string& input) {
            std::vector<unsigned char> bytes;
            int high = -1;
            for (unsigned char c : input) {
                int v;
                if (c >= '0' && c <= '9')      v = c - '0';
                else if (c >= 'a' && c <= 'f') v = c - 'a' + 10;
                else if (c >= 'A' && c <= 'F') v = c - 'A' + 10;
                else continue;

                if (high < 0) {
                    high = v;
                } else {
                    bytes.push_back(static_cast<unsigned char>(high * 16 + v));
                    high = -1;
                }
            }
            return bytes;
        }

        static std::string bytes_to_hex(const std::vector<unsigned char>& bytes, const std::string& sep = "") {
            std::string out;
            char buf[3];
            for (std::size_t i = 0; i < bytes.size(); i++) {
                if (i > 0) out += sep;
                std::snprintf(buf, sizeof(buf), "%02x", bytes[i]);
                out += buf;
            }
            return out;
        }

        // Skips anything that isn't a Base64 character
        static std::vector<unsigned char> base64_to_bytes(const std::string& input) {
            std::vector<unsigned char> out;
            unsigned int val = 0;
            int bits = -8;
            for (unsigned char c : input) {
                int d;
                if (c >= 'A' && c <= 'Z')      d = c - 'A';
                else if (c >= 'a' && c <= 'z') d = c - 'a' + 26;
                else if (c >= '0' && c <= '9') d = c - '0' + 52;
                else if (c == '+' || c == '-') d = 62;
                else if (c == '/' || c == '_') d = 63;
                else continue;

                val = ((val << 6) | static_cast<unsigned int>(d)) & 0xFFFFF;
                bits += 6;
                if (bits >= 0) {
                    out.push_back(static_cast<unsigned char>((val >> bits) & 0xFF));
                    bits -= 8;
                }
            }
            return out;
        }

        // The input is UTF-8. Latin1 means one byte per character, decode it and keep each character code up to 255.
        static std::vector<unsigned char> latin1_to_bytes(const std::string& s) {
            std::vector<unsigned char> out;
            std::size_t i = 0;
            while (i < s.size()) {
                unsigned char c = static_cast<unsigned char>(s[i]);
                unsigned int cp;
                std::size_t extra;
                if (c < 0x80)              { cp = c;        extra = 0; }
                else if ((c & 0xE0) == 0xC0) { cp = c & 0x1F; extra = 1; }
                else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; extra = 2; }
                else if ((c & 0xF8) == 0xF0) { cp = c & 0x07; extra = 3; }
                else { out.push_back(c); i++; continue; }   // not valid UTF-8: keep the byte

                if (i + extra >= s.size() + (extra == 0 ? 1 : 0) && extra > 0) {
                    out.push_back(c); i++; continue;
                }
                for (std::size_t k = 1; k <= extra; k++) {
                    cp = (cp << 6) | (static_cast<unsigned char>(s[i + k]) & 0x3F);
                }
                out.push_back(cp <= 0xFF ? static_cast<unsigned char>(cp) : static_cast<unsigned char>('?'));
                i += extra + 1;
            }
            return out;
        }

        // AES block cipher 

        struct AESContext {
            unsigned char rk[240];   // expanded round keys
            int rounds;
        };

        static unsigned char rotl8(unsigned char x, int s) {
            return static_cast<unsigned char>((x << s) | (x >> (8 - s)));
        }

        static unsigned char xtime(unsigned char x) {
            return static_cast<unsigned char>((x << 1) ^ ((x & 0x80) ? 0x1B : 0));
        }

        // The S-box, generated once from its definition instead of typing in 256 values
        static const unsigned char* sbox() {
            static unsigned char table[256];
            static bool ready = false;
            if (!ready) {
                unsigned char p = 1, q = 1;
                do {
                    p = static_cast<unsigned char>(p ^ (p << 1) ^ ((p & 0x80) ? 0x1B : 0));   // p *= 3
                    q ^= static_cast<unsigned char>(q << 1);                                   // q /= 3
                    q ^= static_cast<unsigned char>(q << 2);
                    q ^= static_cast<unsigned char>(q << 4);
                    if (q & 0x80) q ^= 0x09;
                    table[p] = static_cast<unsigned char>(q ^ rotl8(q, 1) ^ rotl8(q, 2) ^ rotl8(q, 3) ^ rotl8(q, 4) ^ 0x63);
                } while (p != 1);
                table[0] = 0x63;
                ready = true;
            }
            return table;
        }

        // Key must be 16, 24 or 32 bytes
        static void aes_init(AESContext& ctx, const std::vector<unsigned char>& key) {
            const unsigned char* S = sbox();
            std::size_t nk = key.size() / 4;
            ctx.rounds = static_cast<int>(nk) + 6;
            std::size_t totalWords = 4 * (ctx.rounds + 1);

            std::copy(key.begin(), key.end(), ctx.rk);
            unsigned char rcon = 1;
            for (std::size_t i = nk; i < totalWords; i++) {
                unsigned char t[4];
                std::copy(ctx.rk + 4 * (i - 1), ctx.rk + 4 * i, t);
                if (i % nk == 0) {
                    unsigned char first = t[0];
                    t[0] = static_cast<unsigned char>(S[t[1]] ^ rcon);
                    t[1] = S[t[2]];
                    t[2] = S[t[3]];
                    t[3] = S[first];
                    rcon = xtime(rcon);
                } else if (nk > 6 && i % nk == 4) {
                    for (int j = 0; j < 4; j++) t[j] = S[t[j]];
                }
                for (int j = 0; j < 4; j++) {
                    ctx.rk[4 * i + j] = static_cast<unsigned char>(ctx.rk[4 * (i - nk) + j] ^ t[j]);
                }
            }
        }

        static void aes_encrypt_block(const AESContext& ctx, const unsigned char in[16], unsigned char out[16]) {
            const unsigned char* S = sbox();
            unsigned char s[16];
            for (int i = 0; i < 16; i++) s[i] = static_cast<unsigned char>(in[i] ^ ctx.rk[i]);

            for (int round = 1; round <= ctx.rounds; round++) {
                for (int i = 0; i < 16; i++) s[i] = S[s[i]];                      

                unsigned char t[16];                                               
                for (int c = 0; c < 4; c++)
                    for (int r = 0; r < 4; r++)
                        t[4 * c + r] = s[4 * ((c + r) % 4) + r];
                std::copy(t, t + 16, s);

                if (round != ctx.rounds) {                                         
                    for (int c = 0; c < 4; c++) {
                        unsigned char a0 = s[4 * c], a1 = s[4 * c + 1], a2 = s[4 * c + 2], a3 = s[4 * c + 3];
                        s[4 * c]     = static_cast<unsigned char>(xtime(a0) ^ (xtime(a1) ^ a1) ^ a2 ^ a3);
                        s[4 * c + 1] = static_cast<unsigned char>(a0 ^ xtime(a1) ^ (xtime(a2) ^ a2) ^ a3);
                        s[4 * c + 2] = static_cast<unsigned char>(a0 ^ a1 ^ xtime(a2) ^ (xtime(a3) ^ a3));
                        s[4 * c + 3] = static_cast<unsigned char>((xtime(a0) ^ a0) ^ a1 ^ a2 ^ xtime(a3));
                    }
                }

                for (int i = 0; i < 16; i++) s[i] ^= ctx.rk[16 * round + i];       
            }
            std::copy(s, s + 16, out);
        }

        // ---------- CTR and GCM ----------

        // Adds 1 to the last 32 bits of the block
        static void inc32(unsigned char block[16]) {
            for (int i = 15; i >= 12; i--) {
                if (++block[i] != 0) break;
            }
        }

        static void ctr_crypt(const AESContext& ctx, unsigned char counter[16],
                              const std::vector<unsigned char>& data, std::vector<unsigned char>& out) {
            unsigned char ks[16];
            for (std::size_t off = 0; off < data.size(); off += 16) {
                std::size_t n = std::min<std::size_t>(16, data.size() - off);
                aes_encrypt_block(ctx, counter, ks);
                inc32(counter);
                for (std::size_t i = 0; i < n; i++) out.push_back(static_cast<unsigned char>(data[off + i] ^ ks[i]));
            }
        }

        // Multiplication in GF(2^128)
        static void gf_mult(const unsigned char x[16], const unsigned char y[16], unsigned char out[16]) {
            unsigned char z[16] = {0};
            unsigned char v[16];
            std::copy(y, y + 16, v);
            for (int i = 0; i < 128; i++) {
                if ((x[i / 8] >> (7 - i % 8)) & 1) {
                    for (int j = 0; j < 16; j++) z[j] ^= v[j];
                }
                bool lsb = (v[15] & 1) != 0;
                for (int j = 15; j > 0; j--) {
                    v[j] = static_cast<unsigned char>((v[j] >> 1) | (v[j - 1] << 7));
                }
                v[0] >>= 1;
                if (lsb) v[0] ^= 0xE1;
            }
            std::copy(z, z + 16, out);
        }

        // Feeds data into the GHASH state y
        static void ghash_update(const unsigned char h[16], unsigned char y[16], const unsigned char* data, std::size_t len) {
            for (std::size_t off = 0; off < len; off += 16) {
                unsigned char block[16] = {0};
                std::size_t n = std::min<std::size_t>(16, len - off);
                std::copy(data + off, data + off + n, block);
                for (int i = 0; i < 16; i++) y[i] ^= block[i];
                unsigned char tmp[16];
                gf_mult(y, h, tmp);
                std::copy(tmp, tmp + 16, y);
            }
        }

        static void put_be64(unsigned char* dst, unsigned long long value) {
            for (int i = 0; i < 8; i++) dst[7 - i] = static_cast<unsigned char>(value >> (8 * i));
        }

        // AES-GCM with a 128-bit tag
        static void gcm_encrypt(const AESContext& ctx, const std::vector<unsigned char>& iv,
                                const std::vector<unsigned char>& aad, const std::vector<unsigned char>& plain,
                                std::vector<unsigned char>& out, std::vector<unsigned char>& tag) {
            unsigned char zero[16] = {0}, h[16];
            aes_encrypt_block(ctx, zero, h);

            // Pre-counter block J0
            unsigned char j0[16] = {0};
            if (iv.size() == 12) {
                std::copy(iv.begin(), iv.end(), j0);
                j0[15] = 1;
            } else {
                unsigned char y[16] = {0};
                ghash_update(h, y, iv.data(), iv.size());
                unsigned char lenBlock[16] = {0};
                put_be64(lenBlock + 8, static_cast<unsigned long long>(iv.size()) * 8);
                ghash_update(h, y, lenBlock, 16);
                std::copy(y, y + 16, j0);
            }

            // Encrypt with CTR, starting from J0 + 1
            unsigned char counter[16];
            std::copy(j0, j0 + 16, counter);
            inc32(counter);
            ctr_crypt(ctx, counter, plain, out);

            // Authentication tag
            unsigned char y[16] = {0};
            ghash_update(h, y, aad.data(), aad.size());
            ghash_update(h, y, out.data(), out.size());
            unsigned char lenBlock[16];
            put_be64(lenBlock, static_cast<unsigned long long>(aad.size()) * 8);
            put_be64(lenBlock + 8, static_cast<unsigned long long>(out.size()) * 8);
            ghash_update(h, y, lenBlock, 16);

            unsigned char ej0[16];
            aes_encrypt_block(ctx, j0, ej0);
            tag.resize(16);
            for (int i = 0; i < 16; i++) tag[i] = static_cast<unsigned char>(ej0[i] ^ y[i]);
        }
};

#include "StandardHash.h"

#ifdef _WIN32
#include <windows.h>
#include <bcrypt.h>
#include <cstdio>
#include <map>
#include <stdexcept>
#pragma comment(lib, "bcrypt.lib")

std::string StandardHash::transform(std::string input, std::vector<OptionValue> values) {
    //Chooses algo based on option value.
    static const std::map<std::string, LPCWSTR> algorithms = {
        {"MD5",    BCRYPT_MD5_ALGORITHM},
        {"SHA1",   BCRYPT_SHA1_ALGORITHM},
        {"SHA256", BCRYPT_SHA256_ALGORITHM},
        {"SHA384", BCRYPT_SHA384_ALGORITHM},
        {"SHA512", BCRYPT_SHA512_ALGORITHM},
    };

    std::string name = get_option_value<std::string>("Algorithm", values);
    auto it = algorithms.find(name);
    if (it == algorithms.end()) {
        throw std::runtime_error("unsupported hash algorithm: " + name);
    }

    BCRYPT_ALG_HANDLE hAlgorithm = nullptr;
    NTSTATUS status = BCryptOpenAlgorithmProvider(&hAlgorithm, it->second, NULL, 0);
    if (status != 0) {
        throw std::runtime_error("BCryptOpenAlgorithmProvider failed");
    }

    BCRYPT_HASH_HANDLE hHash;
    DWORD cbHashObject, cbData, cbHash;
    PBYTE pbHashObject, pbHash;

    //Calculate size of a buffer
    status = BCryptGetProperty(hAlgorithm, BCRYPT_OBJECT_LENGTH, (PBYTE)&cbHashObject, sizeof(DWORD), &cbData, 0);
    if (status != 0) {
        throw std::runtime_error("BCryptGetProperty failed");
    }

    //Puts hash on heap
    pbHashObject = (PBYTE)HeapAlloc(GetProcessHeap(), 0, cbHashObject);
    if (pbHashObject == NULL) {
        throw std::runtime_error("HeapAlloc failed");
    }

    //Creates the hash
    status = BCryptCreateHash(hAlgorithm, &hHash, pbHashObject, cbHashObject, NULL, 0, 0);
    if (status != 0) {
        throw std::runtime_error("BCryptCreateHash failed");
    }

    //Hashing input
    status = BCryptHashData(hHash, (PBYTE)input.c_str(), input.length(), 0);
    if (status != 0) {
        throw std::runtime_error("BCryptHashData failed");
    }

    //Gets length 
    status = BCryptGetProperty(hAlgorithm, BCRYPT_HASH_LENGTH, (PBYTE)&cbHash, sizeof(DWORD), &cbData, 0);
    if (status != 0) {
        throw std::runtime_error("BCryptGetProperty failed");
    }

    //Hash buffer to heap
    pbHash = (PBYTE)HeapAlloc(GetProcessHeap(), 0, cbHash);
    if (pbHash == NULL) {
        throw std::runtime_error("HeapAlloc failed");
    }

    //Finishing the hash
    status = BCryptFinishHash(hHash, pbHash, cbHash, 0);
    if (status != 0) {
        throw std::runtime_error("BCryptFinishHash failed");
    }

    //Convert the hash to a string
    std::string output;
    for (DWORD i = 0; i < cbHash; i++) {
        char hex[3];
        snprintf(hex, sizeof(hex), "%02x", pbHash[i]);
        output += hex;
    }

    //Whoever created this fuckass library needs to be shot.
    HeapFree(GetProcessHeap(), 0, pbHash);
    HeapFree(GetProcessHeap(), 0, pbHashObject);
    BCryptDestroyHash(hHash);
    BCryptCloseAlgorithmProvider(hAlgorithm, 0);

    return output;
}
#else
std::string StandardHash::transform(std::string, std::vector<OptionValue>) {
    throw std::runtime_error("Standard Hash requires Windows");
}
#endif

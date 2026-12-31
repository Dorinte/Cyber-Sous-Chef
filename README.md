# Cyber Sous-Chef

A fast, native C++ desktop recreation of CyberChef with **48 built-in tools** for networking, data formatting, encoding, encryption, arithmetic/logic, and hashing. Built for chaining operations offline with zero browser overhead.

## Features

- **48 built-in operations** organized across CyberChef-style expandable categories (Networking, Data Format, Encryption / Encoding, Arithmetic / Logic, and Hashing & Other)
- **Chained operation recipes** so you can pipe data through multiple transforms in sequence
- **Cross-platform builds** compiled for **Windows**, **macOS**, and **Linux**
- **Native C++ desktop app** with fast startup and offline execution

## Getting Started

Download the compiled build for your OS from the **[Releases](https://github.com/Dorinte/Cyber-Sous-Chef/releases)** page (no need to clone the repository):

- **Windows:** Extract the download and run `/bin/CyberSousChef.exe`.
- **macOS & Linux:** Download the matching OS build, extract it, mark the binary executable if needed (`chmod +x <binary>`), and run it directly.

If you'd rather run from the repo itself, clone or download it and launch `/bin/CyberSousChef.exe` on Windows.

## Available Tools (48)

- **Networking (10):** `CIDRCalculator`, `ConvertIPFormat`, `DefangIPAddress`, `DefangURL`, `FangURL`, `GroupIPAddresses`, `ParseEthernetFrame`, `ParseIPv4Header`, `ParseTCP`, `ParseUDP`
- **Data Format (13):** `ConvertLeetSpeak`, `ExtractEmailAddresses`, `FromBaseX`, `FromBinary`, `FromHex`, `FromMorseCode`, `ToBaseX`, `ToBinary`, `ToHex`, `ToMorseCode`, `URLDecode`, `URLEncode`, `Wrap`
- **Encryption / Encoding (12):** `AESDecrypt`, `AESEncrypt`, `AffineCipherDecode`, `AffineCipherEncode`, `AtbashCipher`, `CaesarShift`, `RailFenceCipherDecode`, `RailFenceCipherEncode`, `SubstitutionCypher`, `VigenereDecode`, `VigenereEncode`, `XOR`
- **Arithmetic / Logic (9):** `Divide`, `Mean`, `Median`, `Mode`, `Modulo`, `Multiply`, `StandardDeviation`, `Subtract`, `Sum`
- **Hashing / Other (4):** `CRC32`, `Numberwang`, `ShannonEntropy`, `StandardHash (includes MD5, SHA1, SHA256, SHA384, and SHA512)`

## Built By

Created as a 6-person team project in C++. Contributions and bug reports are welcome via GitHub Issues.

*Note: This repository was copied from a private repo built in collaboration with [@hc20k](https://github.com/hc20k), [@tyty0817](https://github.com/tyty0817), [@slimedawg241](https://github.com/slimedawg241), and [@Kombustionman](https://github.com/Kombustionman).*

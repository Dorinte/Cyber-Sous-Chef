#pragma once
#include "FromHex.h"
#include "ToBinary.h"
#include "ToHex.h"
#include "FromBinary.h"
#include "FromBaseX.h"
#include "ToBaseX.h"
#include "CaesarShift.h"
#include "ToMorseCode.h"
#include "FromMorseCode.h"
#include "SubstitutionCypher.h"
#include "URLEncode.h"
#include "URLDecode.h"
#include "StandardHash.h"
#include "ConvertLeetSpeak.h"
#include "Sum.h"
#include "Subtract.h"
#include "Multiply.h"
#include "Divide.h"
#include "Modulo.h"
#include "DefangURL.h"
#include "FangURL.h"
#include "DefangIPAddress.h"
#include "GroupIPAddresses.h"
#include "ConvertIPFormat.h"
#include "Wrap.h"
#include "ParseEthernetFrame.h"
#include "ParseIPv4Header.h"
#include "ParseTCP.h"
#include "ParseUDP.h"
#include "Numberwang.h"
#include "CIDRCalculator.h"
#include "AESEncrypt.h"
#include "AESDecrypt.h"
#include "AtbashCipher.h"
#include "XOR.h"
#include "VigenereEncode.h"
#include "VigenereDecode.h"
#include "RailFenceCipherEncode.h"
#include "RailFenceCipherDecode.h"
#include "CRC32.h"
#include "ShannonEntropy.h"
#include "ExtractEmailAddresses.h"
#include "AffineCipherEncode.h"
#include "AffineCipherDecode.h"
#include "Mean.h"
#include "Median.h"
#include "Mode.h"
#include "StandardDeviation.h"

#include <array>

namespace operation_detail {
    template<typename T>
    Operation* instance() {
        static T operation;
        return &operation;
    }
}

inline const auto& get_all_operations() {
    static const std::array operations = {
        // when adding a new operation make sure to register it here
        operation_detail::instance<FromHexOperation>(),
        operation_detail::instance<ToBinaryOperation>(),
        operation_detail::instance<ToHexOperation>(),
        operation_detail::instance<FromBinaryOperation>(),
        operation_detail::instance<FromBaseX>(),
        operation_detail::instance<ToBaseX>(),
        operation_detail::instance<CaesarShift>(),
        operation_detail::instance<ToMorseCode>(),
        operation_detail::instance<FromMorseCode>(),
        operation_detail::instance<SubstitutionCypher>(),
        operation_detail::instance<URLEncode>(),
        operation_detail::instance<URLDecode>(),
        operation_detail::instance<StandardHash>(),
        operation_detail::instance<ConvertLeetSpeak>(),
        operation_detail::instance<Sum>(),
        operation_detail::instance<Subtract>(),
        operation_detail::instance<Multiply>(),
        operation_detail::instance<Divide>(),
        operation_detail::instance<Modulo>(),
        operation_detail::instance<DefangURL>(),
        operation_detail::instance<FangURL>(),
        operation_detail::instance<DefangIPAddress>(),
        operation_detail::instance<GroupIPAddresses>(),
        operation_detail::instance<ConvertIPFormat>(),
        operation_detail::instance<Wrap>(),
        operation_detail::instance<ParseEthernetFrame>(),
        operation_detail::instance<ParseIPv4Header>(),
        operation_detail::instance<ParseTCP>(),
        operation_detail::instance<ParseUDP>(),
        operation_detail::instance<Numberwang>(),
        operation_detail::instance<CIDRCalculator>(),
        operation_detail::instance<AESEncrypt>(),
        operation_detail::instance<AESDecrypt>(),
        operation_detail::instance<AtbashCipher>(),
        operation_detail::instance<XOR>(),
        operation_detail::instance<VigenereEncode>(),
        operation_detail::instance<VigenereDecode>(),
        operation_detail::instance<RailFenceCipherEncode>(),
        operation_detail::instance<RailFenceCipherDecode>(),
        operation_detail::instance<CRC32>(),
        operation_detail::instance<ShannonEntropy>(),
        operation_detail::instance<ExtractEmailAddresses>(),
        operation_detail::instance<AffineCipherEncode>(),
        operation_detail::instance<AffineCipherDecode>(),
        operation_detail::instance<Mean>(),
        operation_detail::instance<Median>(),
        operation_detail::instance<Mode>(),
        operation_detail::instance<StandardDeviation>()
    };
    return operations;
}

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
        operation_detail::instance<Wrap>()
    };
    return operations;
}

#include "CIDRCalculator.h"

std::string CIDRCalculator::transform(std::string input, std::vector<OptionValue> values) {
        const std::string usage = "Error: expected an IPv4 address in CIDR notation.";

        std::string maskFormat = get_option_value<std::string>("Netmask format", values);
        if (maskFormat != "Decimal" && maskFormat != "Binary" && maskFormat != "CIDR") {
            throw std::runtime_error("Invalid netmask format selected.");
        }

        uint32_t ip = 0;
        int prefix = 0;
        if (!parse_cidr(input, ip, prefix)) {
            return usage;
        }

        uint32_t mask = (prefix == 0) ? 0 : (0xFFFFFFFFu << (32 - prefix));
        uint32_t network = ip & mask;
        uint32_t broadcast = network | ~mask;
        uint64_t total = 1ULL << (32 - prefix);

        std::string broadcastStr;
        uint32_t first, last;
        uint64_t usable;

        if (prefix <= 30) {
            broadcastStr = ip_to_str(broadcast);
            first = network + 1;
            last = broadcast - 1;
            usable = total - 2;
        }
        else if(prefix == 31) {
            //Only really used for RFC 3021 ptp links
            broadcastStr = "N/A (/31 point-to-point link)";
            first = network;
            last = broadcast;
            usable = 2;
        }
        else {
            // /32 is a single host subnet
            broadcastStr = "N/A (single host)";
            first = network;
            last = broadcast;
            usable = 1;
        }

        const std::size_t labelWidth = 17;
        auto row = [&](const std::string& label, const std::string& value) {
            std::string line = label;
            if (line.size() < labelWidth) line.append(labelWidth - line.size(), ' ');
            return line + " : " + value + "\n";
        };

        std::string maskStr, wildcardStr;
        if (maskFormat == "Binary") {
            maskStr = ip_to_bin(mask);
            wildcardStr = ip_to_bin(~mask);
        }
        else if (maskFormat == "CIDR") {
            maskStr = "/" + std::to_string(prefix);
            wildcardStr = ip_to_str(~mask);
        }
        else{
            maskStr = ip_to_str(mask);
            wildcardStr = ip_to_str(~mask);
        }

        std::string out;
        out += row("Address", ip_to_str(ip) + "/" + std::to_string(prefix));
        out += row("Network", ip_to_str(network));
        out += row("Netmask", maskStr);
        out += row("Wildcard mask", wildcardStr);
        out += row("Broadcast", broadcastStr);
        out += row("First usable host", ip_to_str(first));
        out += row("Last usable host", ip_to_str(last));
        out += row("Total addresses", std::to_string(total));
        out += row("Usable hosts", std::to_string(usable));

        if (!out.empty()) out.pop_back();   // drop the final newline
        return out;
}

bool CIDRCalculator::parse_cidr(const std::string& text, uint32_t& ip, int& prefix) {
    //Trim whitespace
    std::size_t start = text.find_first_not_of(" \t\r\n");
    std::size_t end = text.find_last_not_of(" \t\r\n");
    if (start == std::string::npos) return false;
    std::string s = text.substr(start, end - start + 1);

    std::size_t slash = s.find('/');
    if (slash == std::string::npos) return false;

    std::string addr = s.substr(0, slash);
    std::string pfx = s.substr(slash + 1);

    //Prefix 0-32 or 1-2 digits
    if (pfx.empty() || pfx.size() > 2) return false;
    for (char c : pfx) if (c < '0' || c > '9') return false;
    prefix = std::stoi(pfx);
    if (prefix > 32) return false;

    //Address 1-3 digits 0-255 ea
    ip = 0;
    int octets = 0;
    std::size_t i = 0;
    while (i <= addr.size()) {
        std::size_t dot = addr.find('.', i);
        if (dot == std::string::npos) dot = addr.size();
        std::string part = addr.substr(i, dot - i);

        if (part.empty() || part.size() > 3) return false;
        for (char c : part) if (c < '0' || c > '9') return false;
        int value = std::stoi(part);
        if (value > 255) return false;

        ip = (ip  << 8) | static_cast<uint32_t>(value);
        octets++;
        i = dot + 1;
        if (dot == addr.size()) break;
    }
    return octets == 4;
}

#include "../include/interpreter.h"
#include "../include/module_registry.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <string>
#include <vector>

namespace string_lib {

std::string upper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return s;
}

std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
    return s.substr(start, end - start);
}

bool contains(const std::string& s, const std::string& sub) {
    return s.find(sub) != std::string::npos;
}

bool starts_with(const std::string& s, const std::string& prefix) {
    return s.rfind(prefix, 0) == 0;
}

bool ends_with(const std::string& s, const std::string& suffix) {
    if (suffix.size() > s.size()) return false;
    return s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

std::string replace_all(std::string s, const std::string& from, const std::string& to) {
    if (from.empty()) return s;
    size_t pos = 0;
    while ((pos = s.find(from, pos)) != std::string::npos) {
        s.replace(pos, from.size(), to);
        pos += to.size();
    }
    return s;
}

double length(const std::string& s) { return static_cast<double>(s.size()); }

std::vector<std::string> split(const std::string& s, const std::string& delim) {
    std::vector<std::string> out;
    if (delim.empty()) {
        for (char c : s) out.push_back(std::string(1, c));
        return out;
    }
    size_t start = 0;
    size_t pos = 0;
    while ((pos = s.find(delim, start)) != std::string::npos) {
        out.push_back(s.substr(start, pos - start));
        start = pos + delim.size();
    }
    out.push_back(s.substr(start));
    return out;
}

std::string join(const std::vector<std::string>& items, const std::string& delim) {
    std::string out;
    for (size_t i = 0; i < items.size(); ++i) {
        if (i) out += delim;
        out += items[i];
    }
    return out;
}

std::string substring(const std::string& s, int start, int len) {
    if (start < 0) start = 0;
    if (start > static_cast<int>(s.size())) return "";
    if (len < 0) len = 0;
    if (start + len > static_cast<int>(s.size())) len = static_cast<int>(s.size()) - start;
    return s.substr(static_cast<size_t>(start), static_cast<size_t>(len));
}

std::string left(const std::string& s, int n) {
    if (n <= 0) return "";
    if (n >= static_cast<int>(s.size())) return s;
    return s.substr(0, static_cast<size_t>(n));
}

std::string right(const std::string& s, int n) {
    if (n <= 0) return "";
    if (n >= static_cast<int>(s.size())) return s;
    return s.substr(s.size() - static_cast<size_t>(n));
}

std::string repeat(const std::string& s, int count) {
    if (count <= 0) return "";
    std::string out;
    out.reserve(s.size() * static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) out += s;
    return out;
}

std::string reverse(std::string s) {
    std::reverse(s.begin(), s.end());
    return s;
}

double index_of(const std::string& s, const std::string& sub) {
    size_t pos = s.find(sub);
    if (pos == std::string::npos) return -1.0;
    return static_cast<double>(pos);
}

double last_index_of(const std::string& s, const std::string& sub) {
    size_t pos = s.rfind(sub);
    if (pos == std::string::npos) return -1.0;
    return static_cast<double>(pos);
}

std::string pad_left(const std::string& s, int width, const std::string& ch) {
    if (width <= static_cast<int>(s.size()) || ch.empty()) return s;
    return repeat(ch, width - static_cast<int>(s.size())) + s;
}

std::string pad_right(const std::string& s, int width, const std::string& ch) {
    if (width <= static_cast<int>(s.size()) || ch.empty()) return s;
    return s + repeat(ch, width - static_cast<int>(s.size()));
}

std::string remove_all(const std::string& s, const std::string& sub) {
    return replace_all(s, sub, "");
}

double count(const std::string& s, const std::string& sub) {
    if (sub.empty()) return 0.0;
    size_t pos = 0;
    int c = 0;
    while ((pos = s.find(sub, pos)) != std::string::npos) {
        ++c;
        pos += sub.size();
    }
    return static_cast<double>(c);
}

std::string capitalize(std::string s) {
    if (s.empty()) return s;
    s[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(s[0])));
    for (size_t i = 1; i < s.size(); ++i) {
        s[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(s[i])));
    }
    return s;
}

std::string title(std::string s) {
    bool newWord = true;
    for (char& c : s) {
        if (std::isspace(static_cast<unsigned char>(c))) {
            newWord = true;
        } else if (newWord) {
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            newWord = false;
        } else {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
    }
    return s;
}

bool is_alpha(const std::string& s) {
    if (s.empty()) return false;
    return std::all_of(s.begin(), s.end(), [](unsigned char c) { return std::isalpha(c) != 0; });
}

bool is_digit(const std::string& s) {
    if (s.empty()) return false;
    return std::all_of(s.begin(), s.end(), [](unsigned char c) { return std::isdigit(c) != 0; });
}

bool is_alnum(const std::string& s) {
    if (s.empty()) return false;
    return std::all_of(s.begin(), s.end(), [](unsigned char c) { return std::isalnum(c) != 0; });
}

bool is_space(const std::string& s) {
    if (s.empty()) return false;
    return std::all_of(s.begin(), s.end(), [](unsigned char c) { return std::isspace(c) != 0; });
}

std::string char_at(const std::string& s, int idx) {
    if (idx < 0 || idx >= static_cast<int>(s.size())) return "";
    return std::string(1, s[static_cast<size_t>(idx)]);
}

std::string from_char(int code) {
    if (code < 0) code = 0;
    if (code > 255) code = 255;
    return std::string(1, static_cast<char>(code));
}

double to_char(const std::string& s) {
    if (s.empty()) return -1.0;
    return static_cast<double>(static_cast<unsigned char>(s[0]));
}

std::string remove_prefix(const std::string& s, const std::string& prefix) {
    if (starts_with(s, prefix)) return s.substr(prefix.size());
    return s;
}

std::string remove_suffix(const std::string& s, const std::string& suffix) {
    if (!ends_with(s, suffix)) return s;
    return s.substr(0, s.size() - suffix.size());
}

} // namespace string_lib

extern "C" __declspec(dllexport)
void register_module() {
    module_registry::registerModule("string", [](Interpreter& interp) {
                    interp.registerModuleFunction("string", "upper", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 1, "string.upper");
                        return Value::fromString(string_lib::upper(interp.expectString(args[0], "string.upper expects string")));
                    });
                    interp.registerModuleFunction("string", "lower", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 1, "string.lower");
                        return Value::fromString(string_lib::lower(interp.expectString(args[0], "string.lower expects string")));
                    });
                    interp.registerModuleFunction("string", "trim", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 1, "string.trim");
                        return Value::fromString(string_lib::trim(interp.expectString(args[0], "string.trim expects string")));
                    });
                    interp.registerModuleFunction("string", "contains", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.contains");
                        return Value::fromBool(string_lib::contains(
                            interp.expectString(args[0], "string.contains expects string"),
                            interp.expectString(args[1], "string.contains expects string")));
                    });
                    interp.registerModuleFunction("string", "starts_with", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.starts_with");
                        return Value::fromBool(string_lib::starts_with(
                            interp.expectString(args[0], "string.starts_with expects string"),
                            interp.expectString(args[1], "string.starts_with expects string")));
                    });
                    interp.registerModuleFunction("string", "ends_with", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.ends_with");
                        return Value::fromBool(string_lib::ends_with(
                            interp.expectString(args[0], "string.ends_with expects string"),
                            interp.expectString(args[1], "string.ends_with expects string")));
                    });
                    interp.registerModuleFunction("string", "replace", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 3, "string.replace");
                        return Value::fromString(string_lib::replace_all(
                            interp.expectString(args[0], "string.replace expects string"),
                            interp.expectString(args[1], "string.replace expects string"),
                            interp.expectString(args[2], "string.replace expects string")));
                    });
                    interp.registerModuleFunction("string", "length", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 1, "string.length");
                        return Value::fromNumber(string_lib::length(interp.expectString(args[0], "string.length expects string")));
                    });
                    interp.registerModuleFunction("string", "split", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.split");
                        auto parts = string_lib::split(
                            interp.expectString(args[0], "string.split expects string"),
                            interp.expectString(args[1], "string.split expects string"));
                        std::vector<Value> out;
                        out.reserve(parts.size());
                        for (const auto& p : parts) out.push_back(Value::fromString(p));
                        return Value::fromList(std::move(out));
                    });
                    interp.registerModuleFunction("string", "join", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.join");
                        if (args[0].type != ValueType::LIST) {
                            throw std::runtime_error("string.join expects list as first arg");
                        }
                        std::vector<std::string> items;
                        items.reserve(args[0].list.size());
                        for (const auto& v : args[0].list) items.push_back(interp.valueToStringPublic(v));
                        return Value::fromString(string_lib::join(items, interp.expectString(args[1], "string.join expects separator string")));
                    });
                    interp.registerModuleFunction("string", "substring", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 3, "string.substring");
                        return Value::fromString(string_lib::substring(
                            interp.expectString(args[0], "string.substring expects string"),
                            static_cast<int>(interp.expectNumber(args[1], "string.substring expects number")),
                            static_cast<int>(interp.expectNumber(args[2], "string.substring expects number"))));
                    });
                    interp.registerModuleFunction("string", "left", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.left");
                        return Value::fromString(string_lib::left(
                            interp.expectString(args[0], "string.left expects string"),
                            static_cast<int>(interp.expectNumber(args[1], "string.left expects number"))));
                    });
                    interp.registerModuleFunction("string", "right", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.right");
                        return Value::fromString(string_lib::right(
                            interp.expectString(args[0], "string.right expects string"),
                            static_cast<int>(interp.expectNumber(args[1], "string.right expects number"))));
                    });
                    interp.registerModuleFunction("string", "repeat", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.repeat");
                        return Value::fromString(string_lib::repeat(
                            interp.expectString(args[0], "string.repeat expects string"),
                            static_cast<int>(interp.expectNumber(args[1], "string.repeat expects number"))));
                    });
                    interp.registerModuleFunction("string", "reverse", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 1, "string.reverse");
                        return Value::fromString(string_lib::reverse(interp.expectString(args[0], "string.reverse expects string")));
                    });
                    interp.registerModuleFunction("string", "index_of", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.index_of");
                        return Value::fromNumber(string_lib::index_of(
                            interp.expectString(args[0], "string.index_of expects string"),
                            interp.expectString(args[1], "string.index_of expects string")));
                    });
                    interp.registerModuleFunction("string", "last_index_of", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.last_index_of");
                        return Value::fromNumber(string_lib::last_index_of(
                            interp.expectString(args[0], "string.last_index_of expects string"),
                            interp.expectString(args[1], "string.last_index_of expects string")));
                    });
                    interp.registerModuleFunction("string", "pad_left", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 3, "string.pad_left");
                        return Value::fromString(string_lib::pad_left(
                            interp.expectString(args[0], "string.pad_left expects string"),
                            static_cast<int>(interp.expectNumber(args[1], "string.pad_left expects number")),
                            interp.expectString(args[2], "string.pad_left expects string")));
                    });
                    interp.registerModuleFunction("string", "pad_right", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 3, "string.pad_right");
                        return Value::fromString(string_lib::pad_right(
                            interp.expectString(args[0], "string.pad_right expects string"),
                            static_cast<int>(interp.expectNumber(args[1], "string.pad_right expects number")),
                            interp.expectString(args[2], "string.pad_right expects string")));
                    });
                    interp.registerModuleFunction("string", "remove", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.remove");
                        return Value::fromString(string_lib::remove_all(
                            interp.expectString(args[0], "string.remove expects string"),
                            interp.expectString(args[1], "string.remove expects string")));
                    });
                    interp.registerModuleFunction("string", "count", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.count");
                        return Value::fromNumber(string_lib::count(
                            interp.expectString(args[0], "string.count expects string"),
                            interp.expectString(args[1], "string.count expects string")));
                    });
                    interp.registerModuleFunction("string", "capitalize", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 1, "string.capitalize");
                        return Value::fromString(string_lib::capitalize(interp.expectString(args[0], "string.capitalize expects string")));
                    });
                    interp.registerModuleFunction("string", "title", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 1, "string.title");
                        return Value::fromString(string_lib::title(interp.expectString(args[0], "string.title expects string")));
                    });
                    interp.registerModuleFunction("string", "is_alpha", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 1, "string.is_alpha");
                        return Value::fromBool(string_lib::is_alpha(interp.expectString(args[0], "string.is_alpha expects string")));
                    });
                    interp.registerModuleFunction("string", "is_digit", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 1, "string.is_digit");
                        return Value::fromBool(string_lib::is_digit(interp.expectString(args[0], "string.is_digit expects string")));
                    });
                    interp.registerModuleFunction("string", "is_alnum", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 1, "string.is_alnum");
                        return Value::fromBool(string_lib::is_alnum(interp.expectString(args[0], "string.is_alnum expects string")));
                    });
                    interp.registerModuleFunction("string", "is_space", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 1, "string.is_space");
                        return Value::fromBool(string_lib::is_space(interp.expectString(args[0], "string.is_space expects string")));
                    });
                    interp.registerModuleFunction("string", "char_at", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.char_at");
                        return Value::fromString(string_lib::char_at(
                            interp.expectString(args[0], "string.char_at expects string"),
                            static_cast<int>(interp.expectNumber(args[1], "string.char_at expects number"))));
                    });
                    interp.registerModuleFunction("string", "from_char", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 1, "string.from_char");
                        return Value::fromString(string_lib::from_char(static_cast<int>(interp.expectNumber(args[0], "string.from_char expects number"))));
                    });
                    interp.registerModuleFunction("string", "to_char", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 1, "string.to_char");
                        return Value::fromNumber(string_lib::to_char(interp.expectString(args[0], "string.to_char expects string")));
                    });
                    interp.registerModuleFunction("string", "remove_prefix", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.remove_prefix");
                        return Value::fromString(string_lib::remove_prefix(
                            interp.expectString(args[0], "string.remove_prefix expects string"),
                            interp.expectString(args[1], "string.remove_prefix expects string")));
                    });
                    interp.registerModuleFunction("string", "remove_suffix", [&interp](const std::vector<Value>& args) -> Value {
                        interp.expectArity(args, 2, "string.remove_suffix");
                        return Value::fromString(string_lib::remove_suffix(
                            interp.expectString(args[0], "string.remove_suffix expects string"),
                            interp.expectString(args[1], "string.remove_suffix expects string")));
                    });

    });
}

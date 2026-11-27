#ifndef LETI_ESOFT_26_27_B6_CONFIGFILEREADER_H
#define LETI_ESOFT_26_27_B6_CONFIGFILEREADER_H

#include <algorithm>
#include <cctype>
#include <fstream>
#include <string>

using namespace std;

struct ConfigObject {
    wstring persistenceMode;
};

class ConfigFileReader {
private:
    static string trimAscii(const string &str) {
        const string whitespace = " \f\t\v\r\n";
        size_t start = str.find_first_not_of(whitespace);
        if (start == string::npos) {
            return "";
        }
        size_t end = str.find_last_not_of(whitespace);
        return str.substr(start, end - start + 1);
    }

    static wstring string2wstring(const string &str) {
        return wstring(str.begin(), str.end());
    }

public:
    ConfigFileReader() = default;

    ConfigObject getDefault() const {
        ConfigObject out;
        out.persistenceMode = L"memory";
        return out;
    }

    ConfigObject read_config(const string &fileName) const {
        ConfigObject out = this->getDefault();

        ifstream cFile(fileName);
        if (!cFile.is_open()) {
            return out;
        }

        string line;
        while (getline(cFile, line)) {
            string trimmed = trimAscii(line);
            if (trimmed.empty() || trimmed[0] == '#' || trimmed[0] == ';') {
                continue;
            }

            size_t sep = trimmed.find_first_of(" \t=");
            if (sep == string::npos) {
                continue;
            }

            string key = trimmed.substr(0, sep);
            string value = trimAscii(trimmed.substr(sep + 1));
            if (!value.empty() && value[0] == '=') {
                value = trimAscii(value.substr(1));
            }

            transform(key.begin(), key.end(), key.begin(), [](unsigned char ch) {
                return static_cast<char>(toupper(ch));
            });

            if (key == "PERSISTENCE_MODE" && !value.empty()) {
                out.persistenceMode = string2wstring(value);
            }
        }

        return out;
    }
};

#endif // LETI_ESOFT_26_27_B6_CONFIGFILEREADER_H

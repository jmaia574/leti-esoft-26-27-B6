#include "views/Utils.h"

#include <cwctype>
#include "domain/shared/StringUtils.h"

bool Utils::isNumber(const wstring &value, bool acceptDecimal) const {
    bool decimal = false;
    if (value.empty()) {
        return false;
    }
    for (size_t i = 0; i < value.length(); i++) {
        if (!iswdigit(value[i])) {
            if (i == 0) {
                if (!(value[i] == L'-' || value[i] == L'+')) {
                    return false;
                }
            } else {
                if (acceptDecimal && !decimal) {
                    if (value[i] == L'.') {
                        decimal = true;
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            }
        }
    }
    return true;
}

wstring Utils::readNumber(const wstring &prompt, bool acceptDecimal) {
    wstring input;
    wstring errorMsg = L"\tNot a number (with no decimals).";
    if (acceptDecimal) {
        errorMsg = L"\tNot a number (use '.' as decimal separator).";
    }
    bool valid = false;
    do {
        input = StringUtils::trim(readLine(prompt));
        if (!wcin) {
            return L"0";
        }
        if (isNumber(input, acceptDecimal)) {
            valid = true;
        } else {
            printLine(errorMsg);
        }
    } while (!valid);
    return input;
}

void Utils::printEmptyLine() const {
    wcout << endl;
}

void Utils::printEmptyLines(int count) const {
    for (int i = 0; i < count; i++) {
        printEmptyLine();
    }
}

wstring Utils::string2wstring(const string &str) const {
    return wstring(str.begin(), str.end());
}

void Utils::printLine(const string &line) const {
    wcout << string2wstring(line) << endl;
}

void Utils::printLines(const vector<string> &lines) const {
    for (const string &line : lines) {
        printLine(line);
    }
}

void Utils::printLine(const wstring &line) const {
    wcout << line << endl;
}

void Utils::printLines(const vector<wstring> &lines) const {
    for (const wstring &line : lines) {
        printLine(line);
    }
}

wstring Utils::readLine(const wstring &prompt) {
    wstring input;
    wcout << prompt << L": ";
    getline(wcin, input);
    return input;
}

wstring Utils::readNonEmptyLine(const wstring &prompt) {
    wstring input;
    do {
        input = readLine(prompt);
        if (!wcin) {
            return L"";
        }
    } while (!StringUtils::ensureNotNullOrEmpty(input));
    return input;
}

bool Utils::readBoolean(const wstring &prompt) {
    wstring input;
    bool valid = false;
    do {
        input = StringUtils::toUpperCase(StringUtils::trim(readLine(prompt + L" (Y/N)")));
        if (!wcin) {
            return false;
        }
        if (input == L"Y" || input == L"N") {
            valid = true;
        } else {
            printLine(L"\tNot a valid input. Please insert Y(es) or N(o) only.");
        }
    } while (!valid);
    return input == L"Y";
}

int Utils::readInteger(const wstring &prompt) {
    wstring input;
    int result = 0;
    bool valid = false;
    do {
        input = readNumber(prompt, false);
        if (!wcin) {
            return 0;
        }
        try {
            result = stoi(input);
            valid = true;
        } catch (const exception &) {
            printLine(L"\tNot a number (with no decimals).");
        }
    } while (!valid);
    return result;
}

int Utils::readInteger(const wstring &prompt, int min, int max) {
    wstring range = L" (" + to_wstring(min) + L" - " + to_wstring(max) + L")";
    int result = min;
    bool valid = false;
    do {
        result = readInteger(prompt + range);
        if (!wcin) {
            return min;
        }
        if (!(result < min || result > max)) {
            valid = true;
        } else {
            printLine(L"\tNot in the valid range.");
        }
    } while (!valid);
    return result;
}

optional<int> Utils::doSelection(const wstring &prompt,
                                 const vector<wstring> &options,
                                 bool cancel,
                                 const wstring &cancelMsg) {
    optional<int> result = nullopt;
    printLine(prompt);
    if (!options.empty()) {
        for (size_t i = 0; i < options.size(); i++) {
            printLine(L"\t" + to_wstring(i + 1) + L" - " + options[i]);
        }
        printEmptyLine();
        int min = 1;
        if (cancel) {
            printLine(L"\t0 - " + cancelMsg);
            printEmptyLine();
            min--;
        }
        int option = readInteger(L"Your option is", min, static_cast<int>(options.size()));
        result = make_optional(option - 1);
    } else {
        printLine(L"(No options are available.)");
    }
    return result;
}

void Utils::readEnterToContinue() {
    wstring input;
    printEmptyLine();
    wcout << L"Press <enter> to continue... ";
    getline(wcin, input);
}

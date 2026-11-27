#ifndef LETI_ESOFT_26_27_B6_UTILS_H
#define LETI_ESOFT_26_27_B6_UTILS_H

#include <iostream>
#include <optional>
#include <string>
#include <vector>

using namespace std;

class Utils {
private:
    bool isNumber(const wstring &value, bool acceptDecimal) const;
    wstring readNumber(const wstring &prompt, bool acceptDecimal);

public:
    Utils() = default;

    wstring string2wstring(const string &str) const;

    void printEmptyLine() const;
    void printEmptyLines(int count) const;
    void printLine(const string &line) const;
    void printLines(const vector<string> &lines) const;
    void printLine(const wstring &line) const;
    void printLines(const vector<wstring> &lines) const;

    void readEnterToContinue();
    wstring readLine(const wstring &prompt);
    wstring readNonEmptyLine(const wstring &prompt);
    bool readBoolean(const wstring &prompt);
    int readInteger(const wstring &prompt);
    int readInteger(const wstring &prompt, int min, int max);

    optional<int> doSelection(const wstring &prompt,
                              const vector<wstring> &options,
                              bool cancel,
                              const wstring &cancelMsg);
};

#endif // LETI_ESOFT_26_27_B6_UTILS_H

#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <cmath>
#include <cfloat>

using namespace std;

const double INVALID = -999999.99;

bool startsNumber(const string& s, int i) {
    if (isdigit(s[i])) return true;

    if (s[i] == '.') {
        return (i + 1 < s.size() && isdigit(s[i + 1]));
    }

    if (s[i] == '+' || s[i] == '-') {
        if (i + 1 >= s.size()) return false;

        return isdigit(s[i + 1]) || s[i + 1] == '.';
    }

    return false;
}

bool hasLaterNumberStart(const string& s, int start) {
    for (int i = start; i < s.size(); i++) {
        if (startsNumber(s, i)) {
            return true;
        }
    }

    return false;
}

double extractNumeric(const string& str) {
    int n = str.size();

    for (int i = 0; i < n; i++) {

        if (!startsNumber(str, i)) {
            continue;
        }

        int pos = i;
        int sign = 1;

        if (str[pos] == '+' || str[pos] == '-') {
            if (str[pos] == '-') {
                sign = -1;
            }

            pos++;
        }

        long double number = 0.0;
        bool hasDigit = false;

        while (pos < n && isdigit(str[pos])) {
            hasDigit = true;

            number = number * 10 + (str[pos] - '0');

            if (number > DBL_MAX) {
                return INVALID;
            }

            pos++;
        }

        if (pos < n && str[pos] == '.') {

            pos++;

            long double decimalPlace = 0.1;

            while (pos < n && isdigit(str[pos])) {
                hasDigit = true;

                number += (str[pos] - '0') * decimalPlace;

                decimalPlace /= 10;

                pos++;
            }
        }

        if (!hasDigit) {
            continue;
        }

        int exponent = 0;
        int exponentSign = 1;

        if (pos < n && (str[pos] == 'e' || str[pos] == 'E')) {

            pos++;

            if (pos < n && (str[pos] == '+' || str[pos] == '-')) {

                if (str[pos] == '-') {
                    exponentSign = -1;
                }

                pos++;
            }

            if (pos >= n || !isdigit(str[pos])) {
                return INVALID;
            }

            while (pos < n && isdigit(str[pos])) {

                exponent = exponent * 10 + (str[pos] - '0');

                if (exponent > 308) {
                    return INVALID;
                }

                pos++;
            }
        }

        long double value =
            sign * number * pow((long double)10, exponentSign * exponent);

        if (fabsl(value) > DBL_MAX) {
            return INVALID;
        }

        if (pos < n) {

            if (str[pos] == '.') {
                return INVALID;
            }

            if (str[pos] == '+' || str[pos] == '-') {

                if (pos + 1 < n &&
                    (isdigit(str[pos + 1]) || str[pos + 1] == '.')) {

                    return INVALID;
                }
            }

            if (str[pos] == 'e' || str[pos] == 'E') {

                if (pos + 1 < n &&
                    (isdigit(str[pos + 1]) ||
                     str[pos + 1] == '+' ||
                     str[pos + 1] == '-')) {

                    return INVALID;
                }
            }

            if (hasLaterNumberStart(str, pos)) {
                return INVALID;
            }
        }

        return (double)value;
    }

    return INVALID;
}

int main() {

    string input;

    while (true) {

        cout << "Enter a string (or 'END' to quit): ";

        getline(cin, input);

        if (input == "END") {
            cout << "Program terminated." << endl;
            break;
        }

        double result = extractNumeric(input);

        if (result == INVALID) {

            cout << "Invalid input: no valid floating-point number found"
                 << endl;

        } else {

            cout << "Extracted number: "
                 << fixed
                 << setprecision(4)
                 << result
                 << endl;
        }

        cout << endl;
    }

    return 0;
}


#include <iostream>
#include <vector>
#include <string>

using namespace std;


vector<int> computeLPS(const string& pattern) {
    int m = pattern.size();
    vector<int> lps(m, 0);

    int len = 0;   
    int i = 1;

    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                // Use previously computed value (don't increment i)
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}

int main() {
    string pattern = "ABABCABAB";
    cout << "Pattern : " << pattern << endl;
    cout << "Index   : ";
    for (int i = 0; i < (int)pattern.size(); i++) cout << i << " ";
    cout << endl;
    cout << "Char    : ";
    for (char c : pattern) cout << c << " ";
    cout << endl;

    vector<int> lps = computeLPS(pattern);

    cout << "LPS     : ";
    for (int val : lps) cout << val << " ";
    cout << endl;

    cout << "\nStep-by-step LPS explanation:" << endl;
    string[] names = {"A","B","A","B","C","A","B","A","B"};
    for (int i = 0; i < (int)pattern.size(); i++) {
        cout << "  lps[" << i << "] = " << lps[i]
             << "  ('" << pattern[i] << "')" << endl;
    }

    return 0;
}


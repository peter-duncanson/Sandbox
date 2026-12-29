#include <iostream>
#include <string>

using namespace::std;

int main(void) {
    string s;

    while (getline(cin, s)) {
        if (s.empty() == false) {
            cout << s << endl;
        } else break;
    }

    return 0;
}

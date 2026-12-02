#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <algorithm>
#include <stdexcept>
using namespace std;

bool is_2_or_3(int i) {
    return i / 10 && !(i / 1000);
}

int main() {
    try {
        ifstream fin("numbers.txt");
        if (!fin.is_open()) {
            throw runtime_error("Cannot open file numbers.txt");
        }

        vector<int> v;
        int x;
        while (fin >> x) {
            if (x < 1 || x > 999) {
                throw out_of_range("Number is not a 1, 2 or 3 digit natural number");
            }
            v.push_back(x);
        }
        if (!fin.eof()) {
            throw invalid_argument("Invalid data in file (not a number)");
        }
        fin.close();

        if (v.empty()) {
            throw runtime_error("File is empty");
        }

        set<int> three;
        set<int> two;

        // for (vector<int>::iterator it = v.begin(); it != v.end(); ++it) {
        //     int num = *it;
        //     int temp = num;
        //     if (num >= 10) {
        //         while (temp > 0) {
        //             int digit = temp % 10;
        //             if (num >= 100) {
        //                 three.insert(digit);
        //             } else {
        //                 two.insert(digit);
        //             }
        //             temp = temp / 10;
        //         }
        //     }
        // }

        vector<int>::iterator it = find_if(v.begin(), v.end(), is_2_or_3);
        while (it != v.end()) {
            int num = *it;
            int temp = num;
            while (temp > 0) {
                int digit = temp % 10;
                if (num >= 100) {
                    three.insert(digit);
                } else {
                    two.insert(digit);
                }
                temp = temp / 10;
            }
            ++it;
            it = find_if(it, v.end(), is_2_or_3);
        }

        set<int> result;
        for (set<int>::iterator it = three.begin(); it != three.end(); ++it) {
            int d = *it;
            if (find(two.begin(), two.end(), d) == two.end()) {
                result.insert(d);
            }
        }

        cout << "Digits in three-digit numbers but not in two-digit: ";
        if (result.empty()) {
            cout << "nothing";
        } else {
            for (set<int>::iterator it = result.begin(); it != result.end(); ++it) {
                int d = *it;
                cout << d << " ";
            }
        }
        cout << endl;
    } catch (const exception &e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}

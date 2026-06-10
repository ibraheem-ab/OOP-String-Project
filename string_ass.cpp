#include <iostream>
#include <string.h>
#include <math.h>
using namespace std;

#pragma warning(disable : 4996)

class String {
private:
    char* s;

public:
    String() : s(NULL) { sets("hello"); }

    String(const char* x) : s(NULL) { sets(x); }

    String(const char y) : s(NULL) {
        char a[2] = { y, NULL };
        sets(a);
    }

    String(const int y) : s(NULL) {
        char a[2] = { y, NULL };
        sets(a);
    }

    String(const String& R) : s(NULL) {
        sets(R.gets());
    }

    ~String() {
        if (s)
            delete[] s;
        s = NULL;
    }

    inline char* gets() const {
        return s;
    }

    inline void sets(const char* p = "goofy") {
        this->~String();
        s = strdup(p);
    }

    friend ostream& operator<<(ostream& out, const String& R) {
        out << R.gets();
        return out;
    }

    friend istream& operator>>(istream& in, String& R) {
        char* p = new char[10000];
        cout << "Enter string: ";
        in >> p;
        R.sets(p);
        delete[] p;
        return in;
    }

    String& operator=(const String& R) {
        if (this != &R)
            sets(R.gets());
        return *this;
    }

    String& operator=(const char* R) {
        sets(R);
        return *this;
    }

    String& operator=(const char R) {
        String T = R;
        *this = T;
        return *this;
    }

    String& operator=(const int R) {
        *this = char(R);
        return *this;
    }

    String operator+(const String& R) {
        char* p = new char[strlen(gets()) + strlen(R.gets()) + 1];
        strcpy(p, gets());
        strcat(p, R.gets());
        String T = p;
        delete[] p;
        return T;
    }

    String operator+(const char* R) {
        String T(R);
        T = *this + T;
        return T;
    }

    String operator+(const char R) {
        String T(R);
        T = *this + T;
        return T;
    }

    String operator+(const int R) {
        String T(R);
        T = *this + T;
        return T;
    }

    String operator+=(const String& R) {
        return *this = *this + R;
    }

    String operator+=(const char* R) {
        return *this = *this + R;
    }

    String operator+=(const char R) {
        return *this = *this + R;
    }

    String operator+=(const int R) {
        return *this = *this + R;
    }

    String operator-(const String& R) {
        char* l = strdup(gets());
        char* r = R.gets();
        char* M = NULL;
        while (M = strstr(l, r)) {
            char* q = M + strlen(r);
            strcpy(M, q);
        }
        String T = l;
        delete[] l;
        return T;
    }

    String operator-(const char* R) {
        String T = R;
        T = *this - T;
        return T;
    }

    String operator-(const char R) {
        String T = R;
        T = *this - T;
        return T;
    }

    String operator-(const int R) {
        String T = R;
        T = *this - T;
        return T;
    }

    String operator-=(const String& R) {
        return *this = *this - R;
    }

    String operator-=(const char* R) {
        return *this = *this - R;
    }

    String operator-=(const char R) {
        return *this = *this - R;
    }

    String operator-=(const int R) {
        return *this = *this - R;
    }
};



void display(String k[], int n) {
    cout << "\n*********** String List ***********\n";
    for (int i = 0; i < n; i++) {
        cout << "[" << i << "] " << k[i] << endl;
    }
}

void sort(String s[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (strcmp(s[j].gets(), s[j + 1].gets()) > 0) {
                String temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
}

int search(String ss[], int n, const String& t) {
    for (int i = 0; i < n; i++)
        if (strcmp(ss[i].gets(), t.gets()) == 0)
            return i;
    return -1;
}

void replace(String r[], int n, const String& old, const String& up) {
    for (int i = 0; i < n; i++)
        if (strcmp(r[i].gets(), old.gets()) == 0)
            r[i] = up;
}

String merge(String m[], int n) {
    String r = "";
    for (int i = 0; i < n; i++) {
        r += m[i];
        r += " ";
    }
    return r;
}



int main() {
    int n;
    cout << "Enter number of strings: ";
    cin >> n;
    while (n<= 0) {
        cout << "Invalid input. Enter a positive number: ";
        cin >> n;
    }


    String* arr = new String[n];

    for (int i = 0; i < n; i++) {
        cout << "Enter string #" << (i + 1) << ": ";
        cin >> arr[i];
    }

    int choice;
    do {
        cout << "\n===== String Menu =====\n";
        cout << "1. Display all strings\n";
        cout << "2. Sort strings\n";
        cout << "3. Search for a string\n";
        cout << "4. Replace a string with another\n";
        cout << "5. Merge all strings\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            display(arr, n);
        }
        else if (choice == 2) {
            sort(arr, n);
            cout << "Strings sorted.\n";
        }
        else if (choice == 3) {
            String t;
            cout << "Enter string to search: ";
            cin >> t;
            int index = search(arr, n, t);
            if (index != -1)
                cout << "Found at index " << index << endl;
            else
                cout << "Not found!\n";
        }
        else if (choice == 4) {
            String old, up;
            cout << "Enter string to replace: ";
            cin >> old;
            cout << "Enter new string: ";
            cin >> up;
            replace(arr, n, old, up);
            cout << "Replacement done.\n";
        }
        else if (choice == 5) {
            String result = merge(arr, n);
            cout << "Merged string: " << result << endl;
        }
        else if (choice == 6) {
            cout << "Exiting program...\n";
        }
        else {
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 6);

    delete[] arr;
    return 0;
}

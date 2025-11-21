#pragma once
#include <iostream>
using namespace std;

class Text {
private:
    string korean;
    string english;
    bool is_korean;
public:
    Text(const string& english, const string& korean, bool is_korean);
    Text(const string& english, const string& korean);
    string getText() const;
    string getText(bool is_korean) const;
    friend ostream& operator<<(ostream& os, const Text& text); // (friend 선언으로 수정)
};
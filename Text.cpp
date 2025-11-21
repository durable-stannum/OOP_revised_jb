#include "Text.hpp"

Text::Text(const string& english, const string& korean, bool is_korean)
    :english(english), korean(korean), is_korean(is_korean) {};
Text::Text(const string& english, const string& korean)
    : english(english), korean(korean), is_korean(false) {} // 기본 영어

string Text::getText() const { return is_korean ? korean : english; }
string Text::getText(bool iskorean) const { return iskorean ? korean : english; }

ostream& operator<<(ostream& os, const Text& text) {
    os << text.getText();
    return os;
}
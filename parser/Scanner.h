#ifndef SCANNER_H
#define SCANNER_H 1

#include <string>
#include <iostream>
#include <vector>

enum {
    NUMBER = 0,
    PLUS = 1,
    MINUS = 2,
    MUL = 3,
    DIV = 4,
    LPAR = 5,
    RPAR = 6,
    X = 7,
    Y = 8,
    NAME = 9,
    CM = 10,
    ENDL = 11,
    ILLEGAL = 12,
    MOD = 13,   // % : остаток от деления
    POW = 14,   // ^ : возведение в степень
    NEG = 15    // унарный минус (создаётся парсером, сканер его не выдаёт)
};

class Token {
public:
    int token;
    double double_value;
    std::string string_value;

    Token(
        int t = ILLEGAL, 
        double v = 0., 
        const std::string& s = std::string()
    ):
        token(t),
        double_value(v),
        string_value(s)
    {}
};

class Scanner {
private:
    std::string txt;
public:
    std::vector<Token> tokens;

    Scanner():
        txt(""),
        tokens()
    {}
    
    void setText(const std::string& s) {
        txt = s;
    }
    
    void parse();
};

std::ostream& operator<<(std::ostream& s, const Token& t);

#endif

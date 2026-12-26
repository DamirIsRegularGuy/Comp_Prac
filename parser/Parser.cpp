#include <ostream>
#include <stdexcept>
#include <map>
#include <cmath>
#include "Parser.h"

// Table of standard functions
class StdFunc {
public:
    int numArgs;
    double (*func1)(double x);
    double (*func2)(double x, double y);

    StdFunc(
        int num_args = 0,
        double (*f1)(double x) = nullptr,
        double (*f2)(double x, double y) = nullptr
    ):
        numArgs(num_args),
        func1(f1),
        func2(f2)
    {}
};

const std::map<const std::string, const StdFunc>
    stdFunctions = {
    { "sin", { 1, sin } },
    { "cos", { 1, cos } }, 
    { "exp", { 1, exp } }, 
    { "log", { 1, log } }, 
    { "ln", { 1, log } }, 
    { "sqrt", { 1, sqrt } }, 
    { "atan", { 1, atan } }, 
    { "arctg", { 1, atan } }, 
    { "atan2", { 2, nullptr, atan2 } }, 
    { "pow", { 2, nullptr, pow } } 
};
    
void Parser::setText(const char *txt) {
    scanner.setText(txt);
    scanner.parse();
    rpn.clear();
    curpos = 0;
}

bool Parser::parse() {
    curpos = 0;
    rpn.clear();    // при повторном parse() и после ошибки не оставляем мусор
    try {
        processS();
        return true;
    } catch (const std::logic_error& e) {
        std::cerr << e.what() << std::endl;
        return false;
    }
}

int Parser::peekToken() const {
    if (curpos >= scanner.tokens.size())
        return ENDL;
    return scanner.tokens[curpos].token;
}

void Parser::skipToken(int lexType) {
    if (curpos >= scanner.tokens.size())
        throw std::logic_error("Unexpected end of formula");
    if (lexType < 0) {
        ++curpos;
    } else {
        if (scanner.tokens[curpos].token != lexType) {
            throw std::logic_error(
                "Syntax: illegal lexeme"
            );
        }
        ++curpos;
    }
}    

// S -> F ENDL
void Parser::processS() {
    processF();
    skipToken(ENDL);
}

// F -> T Ftail
void Parser::processF() {
    processT();
    processFtail();
}

// Ftail -> eps | PLUS T Ftail | MINUS T Ftail
void Parser::processFtail() {
    int token = peekToken();
    if (token == PLUS) {
        skipToken(PLUS);
        processT();
        rpn.push_back(Token(PLUS));
        processFtail();
    } else if (token == MINUS) {
        skipToken(MINUS);
        processT();
        rpn.push_back(Token(MINUS));
        processFtail();
    } else {
        // Nothing to do...
    }
}

// T -> M Ttail
void Parser::processT() {
    processM();
    processTtail();
}

// Ttail -> eps | MUL M Ttail | DIV M Ttail | MOD M Ttail
void Parser::processTtail() {
    int token = peekToken();
    if (token == MUL) {
        skipToken(MUL);
        processM();
        rpn.push_back(Token(MUL));
        processTtail();
    } else if (token == DIV) {
        skipToken(DIV);
        processM();
        rpn.push_back(Token(DIV));
        processTtail();
    } else if (token == MOD) {
        skipToken(MOD);
        processM();
        rpn.push_back(Token(MOD));
        processTtail();
    } else {
        // Nothing to do...
    }
}

// M -> PLUS M | MINUS M | B E
void Parser::processM() {
    int token = peekToken();
    if (token == PLUS) {
        // Унарный плюс: ничего не делает, в ОПЗ не попадает
        skipToken(PLUS);
        processM();
    } else if (token == MINUS) {
        // Унарный минус: операнд, затем NEG
        skipToken(MINUS);
        processM();
        rpn.push_back(Token(NEG));
    } else {
        processB();
        processE();
    }
}

// B -> NUMBER | X | Y | Func | LPAR F RPAR
void Parser::processB() {
    int token = peekToken();
    if (token == NUMBER) {
        rpn.push_back(scanner.tokens[curpos]);
        skipToken(NUMBER);
    } else if (token == NAME) {
        processFunc();
    } else if (token == X) {
        rpn.push_back(scanner.tokens[curpos]);
        skipToken(X);
    } else if (token == Y) {
        rpn.push_back(scanner.tokens[curpos]);
        skipToken(Y);
    } else if (token == LPAR) {
        skipToken(LPAR);
        processF();
        skipToken(RPAR);
    } else {
        throw std::logic_error(
            "Syntax: incorrect multiplier"
        );
    } 
}

// E -> eps | POW M
// Показатель степени - это M, поэтому:
//  * 2^-3 допустимо (M может начинаться с унарного минуса),
//  * 2^3^2 = 2^(3^2) (правая ассоциативность).
void Parser::processE() {
    if (peekToken() == POW) {
        skipToken(POW);
        processM();
        rpn.push_back(Token(POW));
    } else {
        // Nothing to do...
    }
}

void Parser::processFunc() {
    int token = peekToken();
    if (token != NAME) {
        throw std::logic_error(
            "Syntax: incorrect function"
        );
    }
    Token funcName = scanner.tokens[curpos];
    skipToken(NAME);
    skipToken(LPAR);
    processL();
    skipToken(RPAR);
    rpn.push_back(funcName);
}

void Parser::processL() {
    processF();
    processLtail();
}

void Parser::processLtail() {
    int token = peekToken();
    if (token == CM) {
        skipToken(CM);
        processF();
        processLtail();
    } else {
        if (peekToken() != RPAR) {
            throw std::logic_error(
                "Syntax: no closing )"
            );
        }    
    }     
}

double Parser::evaluate(double x, double y) const {
    stack.clear();

    // Снять число со стека (с проверкой на пустоту)
    auto pop = [this]() -> double {
        if (stack.empty())
            throw std::range_error("Stack underflow");
        double v = stack.back();
        stack.pop_back();
        return v;
    };

    for (const auto& token: rpn) {
        switch (token.token) {
        case NUMBER:
            stack.push_back(token.double_value);
            break;
        case X:
            stack.push_back(x);
            break;
        case Y:
            stack.push_back(y);
            break;
        case PLUS: {
            double b = pop(); double a = pop();
            stack.push_back(a + b);
            break;
        }
        case MINUS: {
            double b = pop(); double a = pop();
            stack.push_back(a - b);
            break;
        }
        case MUL: {
            double b = pop(); double a = pop();
            stack.push_back(a * b);
            break;
        }
        case DIV: {
            double b = pop(); double a = pop();
            stack.push_back(a / b);
            break;
        }
        case MOD: {
            double b = pop(); double a = pop();
            stack.push_back(std::fmod(a, b));
            break;
        }
        case POW: {
            double b = pop(); double a = pop();
            stack.push_back(std::pow(a, b));
            break;
        }
        case NEG: {
            double a = pop();
            stack.push_back(-a);
            break;
        }
        case NAME: {
            auto it = stdFunctions.find(token.string_value);
            if (it != stdFunctions.end()) {
                const StdFunc& f = it->second;
                if (f.numArgs == 1) {
                    double a = pop();
                    stack.push_back((*f.func1)(a));
                } else if (f.numArgs == 2) {
                    double b = pop();
                    double a = pop();
                    stack.push_back((*f.func2)(a, b));
                }
            } else {
                std::cerr << "Unknown function: "
                          << token.string_value
                          << std::endl;
                pop();
                stack.push_back(0.);
            }
            break;
        }
        default:
            break;
        }
    } // end for
    if (stack.size() != 1)
        throw std::range_error("Malformed expression");
    return stack.back();
}
        
#ifdef PARSER_TEST 

int main() {
    while (true) {
        std::string formula;
        std::getline(std::cin, formula);
        if (
            !std::cin || formula == "" ||
            formula == "q"
        )
            break;
        Parser parser;
        parser.setText(formula);
        if (!parser.parse()) {
            std::cout << "Syntax error" << std::endl;
        } else {
            for (const Token& token: parser.rpn) {
                std::cout << " " << token;
            }
            std::cout << std::endl;
        
            try {
                double res = parser.evaluate(10., 20.);
                std::cout << "= " << res << std::endl;
            } catch (const std::range_error& e) {
                std::cerr << e.what() << std::endl;
            } 
        }
    } // end while
    return 0;
}

#endif

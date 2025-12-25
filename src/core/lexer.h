#pragma once
#include <string>
#include <vector>
#include <iostream>

enum class TokenType {
    // Keywords
    GIFT,       // var
    WRAP,       // function
    DELIVER,    // return
    SAYHO,      // print
    
    // Control Flow
    NAUGHTY,    // if
    NICE,       // else
    CYCLE,      // while/for
    
    // Types & Literals
    NUMBER,
    STRING,
    IDENTIFIER,
    
    // Operators
    PLUS, MINUS, STAR, SLASH, EQUALS,
    
    // Punctuation
    LPAREN, RPAREN, LBRACE, RBRACE, SEMICOLON, COMMA,
    
    EOF_TOKEN
};

struct Token {
    TokenType type;
    std::string literal;
    int line;
};

class Lexer {
public:
    Lexer(const std::string& source);
    std::vector<Token> scanTokens();

private:
    std::string source;
    std::vector<Token> tokens;
    int start = 0;
    int current = 0;
    int line = 1;

    bool isAtEnd();
    char advance();
    char peek();
    bool match(char expected);
    void addToken(TokenType type);
    void addToken(TokenType type, std::string literal);
    void scanToken();
    void string();
    void number();
    void identifier();
};

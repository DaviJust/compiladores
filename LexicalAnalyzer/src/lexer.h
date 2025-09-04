#ifndef LEXER_H
#define LEXER_H

#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <cctype>

// Definição dos tipos de tokens
enum TokenType {
    // Palavras-chave
    TOK_INICIO = 256,
    TOK_FIM,
    TOK_INT,
    TOK_FLOAT,
    TOK_STRING_TYPE,
    TOK_READ,
    TOK_PRINT,
    TOK_IF,
    TOK_ELSE,
    TOK_WHILE,
    
    // Identificadores e literais
    TOK_ID,
    TOK_NUMERO,
    TOK_STRING_LITERAL,
    
    // Operadores
    TOK_ASSIGN,      // =
    TOK_PLUS,        // +
    TOK_MINUS,       // -
    TOK_MULTIPLY,    // *
    TOK_DIVIDE,      // /
    TOK_GT,          // >
    TOK_LT,          // <
    TOK_GE,          // >=
    TOK_LE,          // <=
    TOK_EQ,          // ==
    TOK_NE,          // !=
    
    // Delimitadores
    TOK_SEMICOLON,   // ;
    TOK_COMMA,       // ,
    TOK_LPAREN,      // (
    TOK_RPAREN,      // )
    TOK_LBRACE,      // {
    TOK_RBRACE,      // }
    
    // Especiais
    TOK_EOF,
    TOK_ERROR
};

struct Token {
    TokenType type;
    std::string lexeme;
    int symbolIndex;  // Para identificadores - índice na tabela de símbolos
    int line;
    int column;
    
    Token(TokenType t = TOK_ERROR, const std::string& lex = "", int idx = -1, int ln = 1, int col = 1)
        : type(t), lexeme(lex), symbolIndex(idx), line(ln), column(col) {}
};

class Lexer {
private:
    std::ifstream file;
    std::string input;
    size_t pos;
    int line;
    int column;
    std::map<std::string, TokenType> keywords;
    std::vector<std::string> symbolTable;
    
    void initKeywords();
    void skipWhitespace();
    void skipComment();
    bool isValidIdChar(char c, bool isFirst = false);
    Token readIdentifier();
    Token readNumber();
    Token readString();
    char peek(int offset = 0);
    char advance();
    int addToSymbolTable(const std::string& identifier);
    
public:
    Lexer(const std::string& filename);
    ~Lexer();
    bool isValid() const;
    Token nextToken();
    void printSymbolTable() const;
};

#endif
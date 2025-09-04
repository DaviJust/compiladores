#include "lexer.h"
#include <algorithm>

Lexer::Lexer(const std::string& filename) : pos(0), line(1), column(1) {
    file.open(filename);
    if (file.is_open()) {
        // Ler todo o arquivo para string
        std::string temp;
        while (std::getline(file, temp)) {
            input += temp + '\n';
        }
        file.close();
    }
    initKeywords();
}

Lexer::~Lexer() {
    if (file.is_open()) {
        file.close();
    }
}

bool Lexer::isValid() const {
    return !input.empty();
}

void Lexer::initKeywords() {
    keywords["inicio"] = TOK_INICIO;
    keywords["fim"] = TOK_FIM;
    keywords["int"] = TOK_INT;
    keywords["float"] = TOK_FLOAT;
    keywords["string"] = TOK_STRING_TYPE;
    keywords["read"] = TOK_READ;
    keywords["print"] = TOK_PRINT;
    keywords["if"] = TOK_IF;
    keywords["else"] = TOK_ELSE;
    keywords["while"] = TOK_WHILE;
}

char Lexer::peek(int offset) {
    size_t newPos = pos + offset;
    if (newPos >= input.length()) {
        return '\0';
    }
    return input[newPos];
}

char Lexer::advance() {
    if (pos >= input.length()) {
        return '\0';
    }
    
    char c = input[pos++];
    if (c == '\n') {
        line++;
        column = 1;
    } else {
        column++;
    }
    return c;
}

void Lexer::skipWhitespace() {
    while (pos < input.length() && std::isspace(input[pos])) {
        advance();
    }
}

void Lexer::skipComment() {
    if (peek() == '-' && peek(1) == '-') {
        advance(); // primeiro -
        advance(); // segundo -
        
        // Verificar se é comentário longo
        if (peek() == '[' && peek(1) == '[') {
            advance(); // primeiro [
            advance(); // segundo [
            
            // Comentário longo - ir até ]]
            int nivel = 1;
            while (pos < input.length() && nivel > 0) {
                if (peek() == '[' && peek(1) == '[') {
                    advance();
                    advance();
                    nivel++;
                } else if (peek() == ']' && peek(1) == ']') {
                    advance();
                    advance();
                    nivel--;
                } else {
                    advance();
                }
            }
        } else {
            // Comentário curto - ir até o final da linha
            while (pos < input.length() && peek() != '\n') {
                advance();
            }
        }
    }
}

bool Lexer::isValidIdChar(char c, bool isFirst) {
    if (isFirst) {
        return std::isalpha(c) || c == '_';
    }
    return std::isalnum(c) || c == '_';
}

Token Lexer::readIdentifier() {
    int startLine = line;
    int startColumn = column;
    std::string identifier;
    
    while (pos < input.length() && isValidIdChar(peek())) {
        identifier += advance();
    }
    
    // Verificar se é palavra-chave
    auto it = keywords.find(identifier);
    if (it != keywords.end()) {
        return Token(it->second, identifier, -1, startLine, startColumn);
    }
    
    // É um identificador - adicionar à tabela de símbolos
    int symbolIndex = addToSymbolTable(identifier);
    return Token(TOK_ID, identifier, symbolIndex, startLine, startColumn);
}

Token Lexer::readNumber() {
    int startLine = line;
    int startColumn = column;
    std::string number;
    bool hasDecimal = false;
    
    // Lidar com sinal
    if (peek() == '+' || peek() == '-') {
        number += advance();
    }
    
    // Ler dígitos
    while (pos < input.length() && std::isdigit(peek())) {
        number += advance();
    }
    
    // Verificar ponto decimal
    if (peek() == '.') {
        hasDecimal = true;
        number += advance();
        
        // Ler dígitos após o ponto
        while (pos < input.length() && std::isdigit(peek())) {
            number += advance();
        }
    }
    
    return Token(TOK_NUMERO, number, -1, startLine, startColumn);
}

Token Lexer::readString() {
    int startLine = line;
    int startColumn = column;
    std::string str;
    
    advance(); // pular a primeira aspas
    
    while (pos < input.length() && peek() != '"') {
        if (peek() == '\\') {
            advance(); // pular a barra
            char escaped = peek();
            switch (escaped) {
                case 'a': str += '\a'; break;
                case 'b': str += '\b'; break;
                case 'f': str += '\f'; break;
                case 'n': str += '\n'; break;
                case 'r': str += '\r'; break;
                case 't': str += '\t'; break;
                case 'v': str += '\v'; break;
                case '\\': str += '\\'; break;
                case '"': str += '"'; break;
                default: str += escaped; break;
            }
            advance();
        } else {
            str += advance();
        }
    }
    
    if (peek() == '"') {
        advance(); // pular a última aspas
    }
    
    return Token(TOK_STRING_LITERAL, str, -1, startLine, startColumn);
}

int Lexer::addToSymbolTable(const std::string& identifier) {
    // Verificar se já existe
    for (size_t i = 0; i < symbolTable.size(); i++) {
        if (symbolTable[i] == identifier) {
            return i + 1; // índices começam em 1
        }
    }
    
    // Adicionar novo
    symbolTable.push_back(identifier);
    return symbolTable.size(); // índice baseado em 1
}

Token Lexer::nextToken() {
    while (pos < input.length()) {
        skipWhitespace();
        
        if (pos >= input.length()) {
            break;
        }
        
        // Verificar comentários
        if (peek() == '-' && peek(1) == '-') {
            skipComment();
            continue;
        }
        
        char c = peek();
        int currentLine = line;
        int currentColumn = column;
        
        // Identificadores e palavras-chave
        if (isValidIdChar(c, true)) {
            return readIdentifier();
        }
        
        // Números
        if (std::isdigit(c) || (c == '-' && std::isdigit(peek(1))) || (c == '+' && std::isdigit(peek(1)))) {
            return readNumber();
        }
        
        // Strings
        if (c == '"') {
            return readString();
        }
        
        // Operadores de comparação e atribuição
        if (c == '=' && peek(1) == '=') {
            advance(); advance();
            return Token(TOK_EQ, "==", -1, currentLine, currentColumn);
        }
        if (c == '!' && peek(1) == '=') {
            advance(); advance();
            return Token(TOK_NE, "!=", -1, currentLine, currentColumn);
        }
        if (c == '<' && peek(1) == '=') {
            advance(); advance();
            return Token(TOK_LE, "<=", -1, currentLine, currentColumn);
        }
        if (c == '>' && peek(1) == '=') {
            advance(); advance();
            return Token(TOK_GE, ">=", -1, currentLine, currentColumn);
        }
        
        // Operadores e delimitadores de um caractere
        advance();
        switch (c) {
            case '=': return Token(TOK_ASSIGN, "=", -1, currentLine, currentColumn);
            case '+': return Token(TOK_PLUS, "+", -1, currentLine, currentColumn);
            case '-': return Token(TOK_MINUS, "-", -1, currentLine, currentColumn);
            case '*': return Token(TOK_MULTIPLY, "*", -1, currentLine, currentColumn);
            case '/': return Token(TOK_DIVIDE, "/", -1, currentLine, currentColumn);
            case '<': return Token(TOK_LT, "<", -1, currentLine, currentColumn);
            case '>': return Token(TOK_GT, ">", -1, currentLine, currentColumn);
            case ';': return Token(TOK_SEMICOLON, ";", -1, currentLine, currentColumn);
            case ',': return Token(TOK_COMMA, ",", -1, currentLine, currentColumn);
            case '(': return Token(TOK_LPAREN, "(", -1, currentLine, currentColumn);
            case ')': return Token(TOK_RPAREN, ")", -1, currentLine, currentColumn);
            case '{': return Token(TOK_LBRACE, "{", -1, currentLine, currentColumn);
            case '}': return Token(TOK_RBRACE, "}", -1, currentLine, currentColumn);
            default:
                return Token(TOK_ERROR, std::string(1, c), -1, currentLine, currentColumn);
        }
    }
    
    return Token(TOK_EOF, "", -1, line, column);
}

void Lexer::printSymbolTable() const {
    std::cout << "\nTabela de Símbolos:\n";
    for (size_t i = 0; i < symbolTable.size(); i++) {
        std::cout << (i + 1) << ": " << symbolTable[i] << std::endl;
    }
}
#include "lexer.h"

std::string getTokenName(TokenType type) {
    switch (type) {
        case TOK_INICIO: return "inicio";
        case TOK_FIM: return "fim";
        case TOK_INT: return "int";
        case TOK_FLOAT: return "float";
        case TOK_STRING_TYPE: return "string";
        case TOK_READ: return "read";
        case TOK_PRINT: return "print";
        case TOK_IF: return "if";
        case TOK_ELSE: return "else";
        case TOK_WHILE: return "while";
        case TOK_ID: return "id";
        case TOK_NUMERO: return "numero";
        case TOK_STRING_LITERAL: return "string_literal";
        case TOK_ASSIGN: return "=";
        case TOK_PLUS: return "+";
        case TOK_MINUS: return "-";
        case TOK_MULTIPLY: return "*";
        case TOK_DIVIDE: return "/";
        case TOK_GT: return ">";
        case TOK_LT: return "<";
        case TOK_GE: return ">=";
        case TOK_LE: return "<=";
        case TOK_EQ: return "==";
        case TOK_NE: return "!=";
        case TOK_SEMICOLON: return ";";
        case TOK_COMMA: return ",";
        case TOK_LPAREN: return "(";
        case TOK_RPAREN: return ")";
        case TOK_LBRACE: return "{";
        case TOK_RBRACE: return "}";
        case TOK_EOF: return "EOF";
        case TOK_ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

void printToken(const Token& token) {
    std::string tokenName = getTokenName(token.type);
    
    if (token.type == TOK_ID) {
        std::cout << "<" << tokenName << ", " << token.symbolIndex << ">" << std::endl;
    } else if (token.type == TOK_NUMERO) {
        std::cout << "<" << tokenName << ", " << token.lexeme << ">" << std::endl;
    } else if (token.type == TOK_STRING_LITERAL) {
        std::cout << "<" << tokenName << ", \"" << token.lexeme << "\">" << std::endl;
    } else {
        std::cout << "<" << tokenName << ", >" << std::endl;
    }
}

int main() {
    // Nome do arquivo fixo - você pode mudar aqui
    std::string arquivo = "teste.txt";
    
    Lexer lexer(arquivo);
    
    if (!lexer.isValid()) {
        std::cerr << "Erro: Não foi possível abrir o arquivo " << arquivo << std::endl;
        return 1;
    }
    
    std::cout << "Sequência de Tokens:" << std::endl;
    
    Token token;
    do {
        token = lexer.nextToken();
        
        if (token.type == TOK_ERROR) {
            std::cerr << "Erro léxico na linha " << token.line 
                      << ", coluna " << token.column 
                      << ": caractere inválido '" << token.lexeme << "'" << std::endl;
            continue;
        }
        
        if (token.type != TOK_EOF) {
            printToken(token);
        }
        
    } while (token.type != TOK_EOF);
    
    lexer.printSymbolTable();
    
    return 0;
}
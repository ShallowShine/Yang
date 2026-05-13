#ifndef TOKEN_H
#define TOKEN_H

typedef enum
{
    TOKEN_EOF = 0, // 文件结束符
    TOKEN_ERROR,   // 错误字符

    // 关键字
    KEYWORD_INT,
    KEYWORD_RETURN,

    NUMBER,     // 字面量数字
    IDENTIFIER, // 变量标识符

    //  操作符
    OPERATOR_PLUS,      // 加号
    OPERATOR_MINUS,     // 减号
    OPERATOR_ASSIGN,    // 等于
    OPERATOR_COLON,     // 冒号 :
    OPERATOR_SEMICOLON, // 分号 ;
    OPERATOR_LPAREN,    // 左括号 (
    OPERATOR_RPAREN,    // 右括号 )
    OPERATOR_LBRACE,    // 左花括号 {
    OPERATOR_RBRACE     // 右花括号 }
} TokenType;

typedef struct
{
    TokenType type;
    char *lexeme;
    int line;
} Token;

const char *tokenTypeToString(TokenType type);
#endif
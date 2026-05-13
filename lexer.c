#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "token.h"
typedef struct
{
    const char *source;
    int position;
    int line;
} Lexer;

void initLexer(Lexer *lexer, const char *source)
{
    lexer->source = source;
    lexer->position = 0;
    lexer->line = 1;
}
char peekChar(Lexer *lexer)
{
    return lexer->source[lexer->position];
}
char advanceChar(Lexer *lexer)
{
    char c = lexer->source[lexer->position++];
    if (c == '\n')
    {
        lexer->line++;
    }
    return c;
}
void skipWhiteSpace(Lexer *lexer)
{
    char c = peekChar(lexer);
    while (c == ' ' || c == '\t' || c == '\n' || c == '\r')
    {
        advanceChar(lexer);
        c = peekChar(lexer);
    }
}

Token parseIdentifierOrKeyword(Lexer *lexer)
{
    int start = lexer->position;
    char c = peekChar(lexer);
    while (isalnum(c) || c == '_')
    {
        advanceChar(lexer);
        c = peekChar(lexer);
    }
    int length = lexer->position - start;
    char *lexeme = (char *)malloc(length + 1);
    strncpy(lexeme, lexer->source + start, length);
    lexeme[length] = '\0';
    Token token;
    token.lexeme = lexeme;
    token.line = lexer->line;
    if (strcmp(lexeme, "Int") == 0)
    {
        token.type = KEYWORD_INT;
    }
    else if (strcmp(lexeme, "return") == 0)
    {
        token.type = KEYWORD_RETURN;
    }
    else
    {
        token.type = IDENTIFIER;
    }
    return token;
}
Token parseNumber(Lexer *lexer)
{
    int start = lexer->position;
    char c = peekChar(lexer);
    while (isdigit(c))
    {
        advanceChar(lexer);
        c = peekChar(lexer);
    }
    int length = lexer->position - start;
    char *lexeme = (char *)malloc(length + 1);
    strncpy(lexeme, lexer->source + start, length);
    lexeme[length] = '\0';
    Token token;
    token.type = NUMBER;
    token.lexeme = lexeme;
    token.line = lexer->line;
    return token;
}
Token getNextToken(Lexer *lexer)
{
    skipWhiteSpace(lexer);
    char c = peekChar(lexer);
    if (c == '\0')
    {
        Token token = {TOKEN_EOF,
                       NULL,
                       lexer->line};
        return token;
    }
    if (isalpha(c) || c == '_')
    {
        return parseIdentifierOrKeyword(lexer);
    }
    if (isdigit(c))
    {
        return parseNumber(lexer);
    }

    Token token;
    token.lexeme = (char *)malloc(2);
    token.lexeme[0] = c;
    token.lexeme[1] = '\0';
    token.line = lexer->line;
    advanceChar(lexer);
    switch (c)
    {
    case '+':
        token.type = OPERATOR_PLUS;
        break;
    case '-':
        token.type = OPERATOR_MINUS;
        break;
    case '=':
        token.type = OPERATOR_ASSIGN;
        break;
    case ':':
        token.type = OPERATOR_COLON;
        break;
    case ';':
        token.type = OPERATOR_SEMICOLON;
        break;
    case '(':
        token.type = OPERATOR_LPAREN;
        break;
    case ')':
        token.type = OPERATOR_RPAREN;
        break;
    case '{':
        token.type = OPERATOR_LBRACE;
        break;
    case '}':
        token.type = OPERATOR_RBRACE;
        break;
    default:
        token.type = TOKEN_ERROR;
        printf("词法错误: 未知字符 '%c' 在第 %d 行\n", c, token.line);
        break;
    }
    return token;
}
const char *tokenTypeToString(TokenType type)
{
    switch (type)
    {
    case TOKEN_EOF:
        return "EOF";
    case TOKEN_ERROR:
        return "ERROR";
    case KEYWORD_INT:
        return "Int";
    case KEYWORD_RETURN:
        return "return";
    case IDENTIFIER:
        return "标识符";
    case NUMBER:
        return "数字";
    case OPERATOR_PLUS:
        return "+";
    case OPERATOR_MINUS:
        return "-";
    case OPERATOR_ASSIGN:
        return "=";
    case OPERATOR_COLON:
        return ":";
    case OPERATOR_SEMICOLON:
        return ";";
    case OPERATOR_LPAREN:
        return "(";
    case OPERATOR_RPAREN:
        return ")";
    case OPERATOR_LBRACE:
        return "{";
    case OPERATOR_RBRACE:
        return "}";
    default:
        return "未知";
    }
}
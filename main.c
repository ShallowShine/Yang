#include <stdio.h>
#include <stdlib.h>
#include "lexer.c"

char *readFile(const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        printf("错误: 无法打开文件 '%s'\n", filename);
        return NULL;
    }
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);
    char *buffer = (char *)malloc(size + 1);
    fread(buffer, 1, size, file);
    buffer[size] = '\0';
    fclose(file);
    return buffer;
}
int main(int argc, char **argv)
{

    if (argc < 2)
    {
        printf("使用方法: %s <源文件>\n", argv[0]);
        return 1;
    }
    char *source = readFile(argv[1]);
    if (!source)
    {
        return 1;
    }
    printf("词法分析结果:\n");
    printf("%-12s %-12s %s\n", "类型", "词素", "行号");
    printf("--------------------------------\n");
    Lexer lexer;
    initLexer(&lexer, source);
    Token token;
    do
    {
        token = getNextToken(&lexer);
        printf("%-12s %-12s %d\n",
               tokenTypeToString(token.type),
               token.lexeme ? token.lexeme : "",
               token.line);
        if (token.lexeme)
        {
            free(token.lexeme);
        }
    } while (token.type != TOKEN_EOF && token.type != TOKEN_ERROR);
    free(source);
    return 0;
}
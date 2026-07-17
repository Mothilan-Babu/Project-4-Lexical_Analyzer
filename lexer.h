#ifndef LEXER_H
#define LEXER_H

#define MAX_KEYWORDS 21
#define MAX_TOKEN_SIZE 100

typedef enum {
    KEYWORD,
    OPERATOR,
    SPECIAL_CHARACTER,
    NUMERIC_CONSTANT,
    FLOAT_CONSTANT,
    CHARCTER_CONSTANT,
    IDENTIFIER,
    STRING,
    LAST,
    UNKNOWN
} TokenType;

typedef struct {
    char buffer[MAX_TOKEN_SIZE];
    TokenType type;
} Token;

FILE* initializeLexer(const char* filename);
Token getNextToken(FILE* );
void categorizeToken(Token* token);
int validate_flie(const char*filename);
int isKeyword(const char* str);
int isOperator(const char* str);
int isSpecialCharacter(char *str);
int isNumericConstant(const char* str);
int isFloatConstant(const char* str);
int isCharacterConstant(const char* str);
int isstring(const char* str);
int isIdentifier(const char* str);
void remove_header(FILE *);
int handle_comment(FILE *);
int validate_flie(const char *filename);
int handle_hex_bin_oct(const char* str);

#endif

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"
#include <unistd.h>
#include <stdlib.h>

static const char *keywords[MAX_KEYWORDS] = {
    "int", "float", "return", "if", "else", "while", "for", "do", "break", "continue",
    "char", "double", "void", "switch", "case", "default", "const", "static", "sizeof", "struct", NULL};

static const char *operators = "+-*/%=!<>|&";
static const char *operator[] = {
    ".", "->",

    "+", "-", "*", "/", "%",
    "++", "--",

    "=", "+=", "-=", "*=", "/=", "%=",
    "&=", "|=", "^=", "<<=", ">>=",

    "==", "!=",
    "<", ">", "<=", ">=",

    "&&", "||",
    "!", "~",

    "&", "|", "^",
    "<<", ">>",

    "?", ":", NULL};
static const char *specialCharacters = ",;:{}()[]";
int numeric_flag = 0;
int opr_flag = 0;
int spl_flag = 0;
int num_flag = 0;
int flo_flag = 0;
int hash_flag = 0;
int string_flag = 0;
int alph_flag = 0;
int str_flag = 0;
int line_count;
int braces_count;
int sqr_brace;

int comt_line = 1;

FILE *initializeLexer(const char *filename)
{
    if (validate_flie(filename) == 0)
    {
        printf("ERROR: Enter the valid .c file\n");
    }
    return fopen(filename, "r");
}

Token getNextToken(FILE *fptr)
{
    remove_header(fptr);
    char buffer[MAX_TOKEN_SIZE];
    int i = 0;
    Token token;
    while (1)
    {
        if (feof(fptr))
        {
            printf("EOF reached\n");
            // Token.type = UNKNOWN;
            // return Token;
            break;
        }
        buffer[i] = getc(fptr);
        // printf("Arambikalama !\n");
        // printf("ch -> %c index -> %d\n",buffer[i],i);
        // sleep(1);
        if (buffer[i] == '(' || buffer[i] == '{')
        {
            braces_count++;
        }
        if (buffer[i] == '[')
        {
            sqr_brace++;
        }
        if (buffer[i] == ')' || buffer[i] == '}')
        {
            braces_count--;
            if (braces_count < 0)
            {
                printf("INVALID BRACES\n");
                exit(0);
            }
        }
        if (buffer[i] == ']')
        {
            sqr_brace--;
            if (sqr_brace < 0)
            {
                printf("INVALID BRACES\n");
            }
        }
        if (buffer[i] == '\n' && sqr_brace != 0)
        {
            printf("INVALID SQUARE BRACES\n");
            exit(0);
        }
        if (((buffer[i] == ' ' || buffer[i] == '\t') || (buffer[i] == '\n' || buffer[i] == '\r')) && i == 0)
        {
            continue;
        }
        if (buffer[i] == '/' && i == 0 && comt_line)
        {
            handle_comment(fptr);
            continue;
        }
        comt_line = 1;
        if (((opr_flag == 0 && spl_flag == 0) && (num_flag == 0 && flo_flag == 0)) && (string_flag == 0))
        {
            if (isblank(buffer[i]))
            {
                // printf("----In blank----\n");
                buffer[i] = 0;
                strcpy(token.buffer, buffer);
                categorizeToken(&token);
                // printf("ret1\n");
                // sleep(2);
                return token;
            }
            if (strchr(specialCharacters, buffer[i]))
            {
                // printf("----In spl----\n");
                buffer[i] = 0;
                spl_flag = 1;
                strcpy(token.buffer, buffer);
                fseek(fptr, -1, SEEK_CUR);
                categorizeToken(&token);
                // printf("ret2\n");
                // sleep(2);
                if (i != 0)
                {
                    return token;
                }
                else
                {
                    continue;
                }
            }
            if (strchr(operators, buffer[i]))
            {
                // printf("----In opr----\n");
                // printf("ch in opr -> %c\n",buffer[i]);
                buffer[i] = 0;
                fseek(fptr, -1, SEEK_CUR);
                strcpy(token.buffer, buffer);
                categorizeToken(&token);
                opr_flag = 1;
                // printf("ret3\n");
                // sleep(2);
                if (i != 0)
                {
                    return token;
                }
                else
                {
                    continue;
                }
            }
            if (buffer[i] == '"')
            {
                // printf("----In string----\n");
                buffer[i] = 0;
                strcpy(token.buffer, buffer);
                categorizeToken(&token);
                string_flag = 1;
                // printf("ret4\n");
                // sleep(2);
                if (i != 0)
                {
                    return token;
                }
                else
                {
                    continue;
                }
            }
        }
        else
        {
            if (opr_flag == 1)
            {
                // printf("----In opr main----\n");
                if (strchr(operators, buffer[i]))
                {
                    i++;
                    continue;
                }
                else
                {
                    if (isdigit(buffer[i]))
                    {
                        num_flag = 1;
                    }
                    buffer[i] = 0;
                    opr_flag = 0;
                    fseek(fptr, -1, SEEK_CUR);
                    strcpy(token.buffer, buffer);
                    categorizeToken(&token);
                    // printf("ret5\n");
                    // sleep(2);
                    return token;
                }
            }
            if (spl_flag == 1)
            {
                // printf("----In spl main----\n");
                buffer[++i] = 0;
                spl_flag = 0;
                strcpy(token.buffer, buffer);
                categorizeToken(&token);
                // printf("ret6\n");
                // sleep(2);
                return token;
            }
            if (string_flag == 1)
            {
                // printf("----In string main----\n");
                if (i == 0)
                {
                    buffer[i] = '"';
                    fseek(fptr, -1, SEEK_CUR);
                }
                else
                {
                    if (buffer[i] == '"')
                    {
                        string_flag = 0;
                        buffer[++i] = 0;
                        strcpy(token.buffer, buffer);
                        categorizeToken(&token);
                        // printf("ret7\n");
                        // sleep(2);
                        return token;
                    }
                }
            }
            if (num_flag == 1)
            {
                // printf("----In num_flag main----\n");
                if ((isdigit(buffer[i]) || buffer[i] == '.') || ((buffer[i] >= 'a' && buffer[i] <= 'f') || ((buffer[i] >= 'A' && buffer[i] <= 'F') || (buffer[i] == 'x' || buffer[i] == 'X'))))
                {
                    i++;
                    continue;
                }
                else
                {
                    buffer[++i] = 0;
                    num_flag = 0;
                    fseek(fptr, -1, SEEK_CUR);
                    strcpy(token.buffer, buffer);
                    categorizeToken(&token);
                    numeric_flag = 1;
                    // printf("ret8\n");
                    // sleep(2);
                    return token;
                }
            }
        }
        i++;
    }
    if (sqr_brace != 0 || braces_count != 0)
    {
        printf("INVALID BRACES\n");
        exit(0);
    }
    token.type = UNKNOWN;
    return token;
}

void remove_header(FILE *fptr)
{
    int hash_flag = 0;
    int ch;
    while (1)
    {
        ch = getc(fptr);
        if (ch == '#' || ch == '/')
        {
            // printf("----ch -> %c----\n",ch);
            if (ch == '#')
            {
                hash_flag = 1;
            }
            else
            {
                handle_comment(fptr);
            }
        }
        if ((hash_flag == 0 && ch != '#') && (ch != '\n'))
        {
            fseek(fptr, -1, SEEK_CUR);
            break;
        }
        // printf("hash_flag -> %d\n",hash_flag);
        if (hash_flag == 1)
        {
            // printf("in if !\n");
            if (ch == '\n')
            {
                hash_flag = 0;
            }
        }
    }
}

int handle_comment(FILE *fptr)
{
    char ch;
    char prev_ch;
    int mul_flag = 0, slg_flag = 0;
    ch = getc(fptr);
    if (ch == '*')
    {
        mul_flag = 1;
    }
    else if (ch == '/')
    {
        slg_flag = 1;
    }
    else
    {
        fseek(fptr, -1, SEEK_CUR);
        comt_line = 0;
        return 0;
    }
    while (1)
    {
        ch = getc(fptr);
        if (feof(fptr))
        {
            printf("EOF reached\n");
            // Token.type = UNKNOWN;
            // return Token;
            printf("ERROR : COMMAND LINE NOT CLOSED\n");
        }
        if (slg_flag == 1 && ch == '\n')
        {
            break;
        }
        if (mul_flag == 1 && (ch == '/' && prev_ch == '*'))
        {
            break;
        }
        prev_ch = ch;
    }
    comt_line = 1;
}

void categorizeToken(Token *token)
{
    if (isKeyword(token->buffer) == 1)
    {
        token->type = KEYWORD;
    }
    else if (isNumericConstant(token->buffer) == 1)
    {
        token->type = NUMERIC_CONSTANT;
    }
    else if (isFloatConstant(token->buffer) == 1)
    {
        token->type = FLOAT_CONSTANT;
    }
    else if (isIdentifier(token->buffer) == 1)
    {
        token->type = IDENTIFIER;
    }
    else if (isCharacterConstant(token->buffer) == 1)
    {
        token->type = CHARCTER_CONSTANT;
    }
    else if (isOperator(token->buffer) == 1)
    {
        token->type = OPERATOR;
    }
    else if (isSpecialCharacter(token->buffer) == 1)
    {
        token->type = SPECIAL_CHARACTER;
    }
    else if (isstring(token->buffer) == 1)
    {
        token->type = STRING;
    }
    else
    {
        token->type = LAST;
    }
}

int isKeyword(const char *str)
{
    for (int i = 0; keywords[i] != NULL; i++)
    {
        if (strcmp(keywords[i], str) == 0)
        {
            return 1;
        }
    }
    return 0;
}

int isOperator(const char *str)
{
    int len = strlen(str);
    if (strchr(operators, str[0]) && len == 1 )
    {
        return 1;
    }
    if (len >= 2 && strchr(operators, str[0]))
    {
        for (int i = 0; operator[i] != NULL; i++)
        {
            if (strcmp(str, operator[i]) == 0)
            {
                return 1;
            }
        }
        printf("INVALID OPRATORS\n");
        exit(0);
    }
    return 0;
}

int isSpecialCharacter(char *str)
{
    if (strlen(str) > 2)
    {
        return 0;
    }
    if (strpbrk(str, specialCharacters) == NULL)
    {
        return 0;
    }
    return 1;
}

int isNumericConstant(const char *str)
{
    if (strchr(str, '.'))
    {
        return 0;
    }
    else
    {
        if (str[0] == '0')
        {
            if (handle_hex_bin_oct(str) == 1)
            {
                return 1;
            }
        }
        for (int i = 0; str[i] != 0; i++)
        {
            if (!(isdigit(str[i])))
            {
                return 0;
            }
        }
    }
    return 1;
}

int isFloatConstant(const char *str)
{
    int dot_count = 0;
    if (!(isdigit(str[0])))
    {
        return 0;
    }
    for (int i = 0; str[i] != 0; i++)
    {
        if (str[i] == '.')
        {
            dot_count++;
        }
    }
    if (dot_count != 1)
    {
        return 0;
    }
    int len = strlen(str) - 1;
    for (int i = 0; i < len; i++)
    {
        if (isdigit(str[i]) || str[i] == '.')
        {
            continue;
        }
        else
        {
            return 0;
        }
    }
    if ((str[len] == 'f' || str[len] == 'F' || str[len] == 'l' || str[len] == 'L') || (dot_count == 1 && isdigit(str[len])))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int isCharacterConstant(const char *str)
{
    if ((str[0] == '\'' && str[2] == '\'') && strlen(str) == 3)
    {
        return 1;
    }
    if (strlen(str) == 4 && str[0] == '\'')
    {
        if (str[1] == '\\' && str[0] == '\'' && str[3] == '\'')
        {
            return 1;
        }
        else
        {
            printf("INVALID CHARACTER CONSTANTS \n");
            exit(0);
        }
    }
    int len = strlen(str);
    if (str[0] == '\'' && (len != 3 || len != 4))
    {
        printf("INVALID CHARACTER CONSTANTS \n");
        exit(0);
    }
    return 0;
}

int isstring(const char *str)
{
    int len = strlen(str) - 1;
    if (str[0] == '"' && str[len] == '"')
    {
        return 1;
    }
    return 0;
}

int isIdentifier(const char *str)
{
    if (str[0] >= '0' && str[0] <= '9')
    {
        printf("INVALID HEXADECIMAl NUMBERS \n");
        exit(0);
    }
    for (int i = 0; str[i] != 0; i++)
    {
        if (isalnum(str[i]) || str[i] == '_')
        {
            continue;
        }
        else
        {
            return 0;
        }
    }
    return 1;
}

int validate_flie(const char *filename)
{
    char *ptr;
    if ((ptr = strstr(filename, ".c")) != NULL)
    {
        if (*(ptr + 2) == 0)
        {
            return 1;
        }
    }
    return 0;
}

int handle_hex_bin_oct(const char *str)
{
    if (strlen(str) == 1)
    {
        return 0;
    }
    if (str[1] == 'x' || str[1] == 'X')
    {
        if (str[2] == 0)
        {
            printf("INVALID HEXADECIMAl NUMBERS \n");
            exit(0);
        }
        for (int i = 2; str[i] != 0; i++)
        {
            if (isxdigit(str[i]) && ((str[i] >= 'a' && str[i] <= 'f') || (str[i] >= 'A' && str[i] <= 'F')))
            {
                continue;
            }
            else
            {
                printf("INVALID HEXADECIMAl NUMBERS \n");
                exit(0);
            }
        }
        return 1;
    }
    else if (str[1] == 'b' || str[1] == 'B')
    {
        if (str[2] == 0)
        {
            printf("INVALID HEXADECIMAl NUMBERS \n");
            exit(0);
        }
        for (int i = 2; str[i] != 0; i++)
        {
            if (str[i] == '1' || str[i] == '0')
            {
                continue;
            }
            else
            {
                printf("INVALID BINARY NUMBERS \n");
                exit(0);
            }
        }
        return 1;
    }
    else if (isdigit(str[1]))
    {
        for (int i = 0; str[i] != 0; i++)
        {
            if (str[i] >= '0' && str[i] < '8')
            {
                continue;
            }
            else
            {
                printf("INVALID OCTAL NUMBERS \n");
                exit(0);
            }
        }
        return 1;
    }
}
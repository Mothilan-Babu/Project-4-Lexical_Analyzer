#include <stdio.h>
#include <unistd.h>
#include "lexer.h"

int main(int argc, char *argv[])
{
    FILE *fptr = initializeLexer(argv[1]);
    Token token;
    while ((token = getNextToken(fptr)).type != UNKNOWN)
    {
        printf("--------------------------------------------------------------------------\n");
        printf("Token : %s,", token.buffer);
        if (token.type == KEYWORD)
        {
            printf("Type : KEYWORD\n");
        }
        else if (token.type == OPERATOR)
        {
            printf("Type : OPERATOR\n");
        }
        else if (token.type == SPECIAL_CHARACTER)
        {
            printf("Type : SPECIAL CHARACTER\n");
        }
        else if (token.type == NUMERIC_CONSTANT)
        {
            printf("Type : NUMERIC CONSTANT\n");
        }
        else if (token.type == FLOAT_CONSTANT)
        {
            printf("Type : FLOAT_CONSTANT\n");
        }
        else if (token.type == CHARCTER_CONSTANT)
        {
            printf("Type : CHARACTER_CONSTATNT\n");
        }
        else if (token.type == IDENTIFIER)
        {
            printf("Type : IDENTIFIER\n");
        }
        else if (token.type == STRING)
        {
            printf("Type : STRING\n");
        }
        else
        {
            printf("Type : LAST\n");
        }
        // printf("--------------------------------------------------------------------------\n");
        // sleep(1);
    }

    return 0;
}

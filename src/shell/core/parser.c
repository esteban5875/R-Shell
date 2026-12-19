#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "../include/ast.h"
#include "../include/error.h"
#include "../include/tokens.h"

int Parse(const TokenStream* tokens, Parser* out){
    for (out->pos = 0; out->pos < tokens->token_count; out->pos++){
        if(!out->has_open && !tokens->expect_method(((Token) {NULL, 0, WORD}), tokens)){
            RETURN_ERROR(PARSE_EXPECTED_COMMAND);
        }
        
        const Token current = tokens->peek_method(tokens);

        switch(current.type){
            case WORD:
                break;
            default:
                break;
        } //TODO: Parser switch main logic.
    }

    return NO_ERROR;
}

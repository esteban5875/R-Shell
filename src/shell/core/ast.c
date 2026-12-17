#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "../include/ast.h"
#include "../include/error.h"

typedef struct {
    const Token* tokens;
    size_t       count;
    size_t       pos;
} Parser;

static const Token* peek_at(const Parser* p, size_t offset)
{
    (void) p; (void) offset;
    /* TODO */
    return NULL;
}

static const Token* peek(const Parser* p)
{
    (void) p;
    /* TODO */
    return NULL;
}

static const Token* advance(Parser* p)
{
    (void) p;
    /* TODO */
    return NULL;
}

static bool check(const Parser* p, TokenTypeName type)
{
    (void) p; (void) type;
    /* TODO */
    return false;
}

static const Token* match(Parser* p, TokenTypeName type)
{
    (void) p; (void) type;
    /* TODO */
    return NULL;
}

static int unexpected(const Parser* p)
{
    (void) p;
    /* TODO */
    return PARSE_NOT_IMPLEMENTED;
}

static char* dup_token(const Token* t)
{
    (void) t;
    /* TODO */
    return NULL;
}

static int parse_value(Parser* p, AST* out)
{
    (void) p; (void) out;
    /* TODO: switch on peek(p)->type, map to a ValueType, fill out->data.AST_VALUE:
     *   INT -> atoi/strtol, FLOAT -> strtof, CHAR -> unescape token->data[1],
     *   WORD -> VALUE_STRING, REFERENCE -> strip the leading '$', PATH -> dup_token.
     * Set out->tag = AST_VALUE. */
    return PARSE_NOT_IMPLEMENTED;
}

static int parse_flag(Parser* p, struct AST_FLAG* out)
{
    (void) p; (void) out;
    /* TODO: out->name from the FLAG token (strip leading dashes?), then loop
     * parse_value while the next token starts a value, growing out->values. */
    return PARSE_NOT_IMPLEMENTED;
}

static int parse_command(Parser* p, struct AST_COMMAND* out)
{
    (void) p; (void) out;
    /* TODO: expect WORD -> name; decide is_builtin (look the name up in
     * builtin_Names once that enum exists; otherwise name_external = dup_token).
     * Then loop until PIPE or end of input, filling out->argv / out->argc.
     *
     * DESIGN QUESTION: argv is `struct AST_FLAG*`, so where do positional
     * arguments (e.g. the path in `ls /tmp`) go? Options: a FLAG with name ==
     * NULL holding the values, or make argv an AST* of mixed nodes. */
    return PARSE_NOT_IMPLEMENTED;
}

static int parse_pipeline(Parser* p, AST* out)
{
    (void) p; (void) out;
    /* TODO: parse_command into a local; if no PIPE follows, out->tag = AST_COMMAND
     * and out->data.AST_COMMAND = it. Otherwise parse the right command and build
     * AST_PIPE.
     *
     * LIMITATION: AST_PIPE holds exactly two commands by value, so `a | b | c`
     * can't be represented. Make left/right `AST*` if you want chains. */
    return PARSE_NOT_IMPLEMENTED;
}

static int parse_assign(Parser* p, AST* out)
{
    (void) p; (void) out;
    /* TODO: name = dup_token(WORD), match ASSIGN, parse_value into a temp AST,
     * copy its data.AST_VALUE into out->data.AST_ASSIGN.value, out->tag = AST_ASSIGN. */
    return PARSE_NOT_IMPLEMENTED;
}

static int parse_statement(Parser* p, AST* out)
{
    (void) p; (void) out;
    /* TODO: dispatch to parse_assign when the tokens are WORD ASSIGN,
     * otherwise parse_pipeline. */
    return PARSE_NOT_IMPLEMENTED;
}

int Parse(const Token* tokens, size_t count, AST* out)
{
    (void) tokens; (void) count; (void) out;
    /* TODO: build a Parser, call parse_statement, make sure every token was consumed. */
    return PARSE_NOT_IMPLEMENTED;
}

void ast_free(AST* node)
{
    (void) node;
    /* TODO: free everything owned by node, switching on node->tag. */
}

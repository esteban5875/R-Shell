#include <stdio.h>
#include <string.h>

#include "tokens.h"
#include "include/tests.h"

/* Lexer() copies at most this many tokens; the test output buffer must match. */
#define INITIAL_TOKEN_CAPACITY 128

/* ------------------------------------------------------------------ */
/* Unit tests for Lexer()                                               */
/* ------------------------------------------------------------------ */

typedef struct {
    const char*   data;
    TokenTypeName type;
} ExpectedToken;

static const char* type_name(TokenTypeName t){
    static const char* names[] = {
        "WORD", "PIPE", "OPERATOR", "EVAL", "INT", "FLOAT",
        "PATH", "CHAR", "FLAG", "REFERENCE", "WHITESPACE", "UNKNOWN"
    };

    return ((size_t) t < sizeof(names) / sizeof(names[0])) ? names[t] : "?";
}

static int run_lexer_case(const char* name, const char* input,
                          const ExpectedToken* expected, size_t count)
{
    Token out[INITIAL_TOKEN_CAPACITY];
    char  buffer[256];
    int   failures = 0;

    memset(out, 0, sizeof(out));
    snprintf(buffer, sizeof(buffer), "%s", input);   

    int rc = Lexer(buffer, out, TokenTypes);

    if (rc != 0){
        printf("  FAIL [%s] Lexer returned %d, expected 0\n", name, rc);
        return 1;
    }

    for (size_t i = 0; i < count; i++)
    {
        if (out[i].data == NULL || strcmp(out[i].data, expected[i].data) != 0){
            printf("  FAIL [%s] token %zu: data \"%s\", expected \"%s\"\n",
                   name, i, out[i].data ? out[i].data : "(null)", expected[i].data);
            failures++;
            continue;
        }

        if (out[i].len != strlen(expected[i].data)){
            printf("  FAIL [%s] token %zu (\"%s\"): len %zu, expected %zu\n",
                   name, i, expected[i].data, out[i].len, strlen(expected[i].data));
            failures++;
        }

        if (out[i].type != expected[i].type){
            printf("  FAIL [%s] token %zu (\"%s\"): type %s, expected %s\n",
                   name, i, expected[i].data,
                   type_name(out[i].type), type_name(expected[i].type));
            failures++;
        }
    }

   
    if (out[count].data != NULL){
        printf("  FAIL [%s] more tokens than the expected %zu (next: \"%s\")\n",
               name, count, out[count].data);
        failures++;
    }

    if (failures == 0) printf("  ok   [%s]\n", name);
    return failures;
}

#define LEXER_CASE(name, input, ...)                                              \
    do {                                                                          \
        const ExpectedToken exp_[] = { __VA_ARGS__ };                             \
        failed += run_lexer_case(name, input, exp_, sizeof(exp_) / sizeof(exp_[0])); \
        total++;                                                                  \
    } while (0)


int run_lexer_tests(void){
    int failed = 0;
    int total  = 0;

    printf("Running Lexer unit tests...\n");

    LEXER_CASE("single word",       "ls",               {"ls", WORD});
    LEXER_CASE("several words",     "echo hello world", {"echo", WORD}, {"hello", WORD}, {"world", WORD});
    LEXER_CASE("flag short",        "-l",               {"-l", FLAG});
    LEXER_CASE("flag long",         "--help",           {"--help", FLAG});
    LEXER_CASE("pipe",              "|",                {"|", PIPE});
    LEXER_CASE("operator ||",       "||",               {"||", OPERATOR});   
    LEXER_CASE("operator &&",       "&&",               {"&&", OPERATOR});
    LEXER_CASE("operator ==",       "==",               {"==", OPERATOR});
    LEXER_CASE("eval arrow",        "->",               {"->", EVAL});       
    LEXER_CASE("absolute path",     "/usr/bin",         {"/usr/bin", PATH});
    LEXER_CASE("relative path",     "./a.out",          {"./a.out", PATH});
    LEXER_CASE("home path",         "~",                {"~", PATH});
    LEXER_CASE("reference",         "$HOME",            {"$HOME", REFERENCE});
    LEXER_CASE("integer",           "42",               {"42", INT});
    LEXER_CASE("float",             "3.14",             {"3.14", FLOAT});   
    LEXER_CASE("char",              "'a'",              {"'a'", CHAR});
    LEXER_CASE("unknown",           "@",                {"@", UNKNOWN});
    failed += run_lexer_case("empty input", "", NULL, 0); total++;      
    LEXER_CASE("pipeline",          "ls -l | grep foo",
               {"ls", WORD}, {"-l", FLAG}, {"|", PIPE}, {"grep", WORD}, {"foo", WORD});
    LEXER_CASE("mixed",             "cat /etc/hosts && echo $USER",
               {"cat", WORD}, {"/etc/hosts", PATH}, {"&&", OPERATOR}, {"echo", WORD}, {"$USER", REFERENCE});

    printf("Lexer tests: %d case(s), %d failed check(s)\n", total, failed);

    return failed;
}

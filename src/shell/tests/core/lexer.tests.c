#include <stdio.h>
#include <string.h>

#include "tokens.h"
#include "include/tests.h"

/* ------------------------------------------------------------------ */
/* Unit tests for Lexer()                                               */
/* ------------------------------------------------------------------ */

typedef struct {
    const char*   data;
    TokenTypeName type;
} ExpectedToken;

static const char* type_name(TokenTypeName t){
    static const char* names[] = {
        "WORD", "PIPE", "INT", "FLOAT", "PATH", "CHAR",
        "FLAG", "ASSIGN", "REFERENCE", "WHITESPACE", "UNKNOWN"
    };

    return ((size_t) t < sizeof(names) / sizeof(names[0])) ? names[t] : "?";
}

static int run_lexer_case(const char* name, const char* input,
                          const ExpectedToken* expected, size_t count)
{
    TokenStream out = {0};
    char  buffer[256];
    int   failures = 0;

    snprintf(buffer, sizeof(buffer), "%s", input);

    int rc = Lexer(buffer, &out, TokenTypes);

    if (rc < 0 || (size_t) rc != count || out.token_count != count){
        printf("  FAIL [%s] Lexer returned %d (token_count %zu), expected token count %zu\n",
               name, rc, out.token_count, count);
        free_tokenstream(&out);
        return 1;
    }

    for (size_t i = 0; i < count; i++)
    {
        if (out.tokens[i].data == NULL || strcmp(out.tokens[i].data, expected[i].data) != 0){
            printf("  FAIL [%s] token %zu: data \"%s\", expected \"%s\"\n",
                   name, i, out.tokens[i].data ? out.tokens[i].data : "(null)", expected[i].data);
            failures++;
            continue;
        }

        if (out.tokens[i].len != strlen(expected[i].data)){
            printf("  FAIL [%s] token %zu (\"%s\"): len %zu, expected %zu\n",
                   name, i, expected[i].data, out.tokens[i].len, strlen(expected[i].data));
            failures++;
        }

        if (out.tokens[i].type != expected[i].type){
            printf("  FAIL [%s] token %zu (\"%s\"): type %s, expected %s\n",
                   name, i, expected[i].data,
                   type_name(out.tokens[i].type), type_name(expected[i].type));
            failures++;
        }
    }

    if (failures == 0) printf("  ok   [%s]\n", name);
    free_tokenstream(&out);
    return failures;
}

#define LEXER_CASE(name, input, ...)                                              \
    do {                                                                          \
        const ExpectedToken exp_[] = { __VA_ARGS__ };                             \
        failed += run_lexer_case(name, input, exp_, sizeof(exp_) / sizeof(exp_[0])); \
        total++;                                                                  \
    } while (0)


/* ------------------------------------------------------------------ */
/* Unit tests for the TokenStream function-pointer methods              */
/* ------------------------------------------------------------------ */

#define STREAM_CHECK(cond, label)                                  \
    do {                                                           \
        total_checks++;                                            \
        if (!(cond)) {                                             \
            printf("  FAIL [%s] %s\n", name, label);               \
            failures++;                                            \
        }                                                          \
    } while (0)

static int total_checks;

static int token_is(Token t, const char* data, TokenTypeName type){
    return t.data != NULL && strcmp(t.data, data) == 0 && t.type == type;
}

static int run_stream_methods_test(void){
    const char* name = "stream methods";
    int failures = 0;
    char buffer[256];
    TokenStream ts = {0};

    snprintf(buffer, sizeof(buffer), "ls -l | grep foo");

    if (Lexer(buffer, &ts, TokenTypes) != 5){
        printf("  FAIL [%s] Lexer did not produce 5 tokens\n", name);
        free_tokenstream(&ts);
        return 1;
    }

    STREAM_CHECK(ts.peek_method    != NULL, "peek_method is set");
    STREAM_CHECK(ts.peek_at_method != NULL, "peek_at_method is set");
    STREAM_CHECK(ts.advance_method != NULL, "advance_method is set");
    STREAM_CHECK(ts.expect_method  != NULL, "expect_method is set");

    if (failures){
        free_tokenstream(&ts);
        return failures;
    }

    /* peek / peek_at at the start of the stream */
    STREAM_CHECK(token_is(ts.peek_method(&ts), "ls", WORD),          "peek at start is \"ls\"");
    STREAM_CHECK(token_is(ts.peek_at_method(0, &ts), "ls", WORD),    "peek_at(0) matches peek");
    STREAM_CHECK(token_is(ts.peek_at_method(2, &ts), "|", PIPE),     "peek_at(2) is \"|\"");
    STREAM_CHECK(token_is(ts.peek_at_method(4, &ts), "foo", WORD),   "peek_at(4) is the last token");
    STREAM_CHECK(ts.peek_at_method(5, &ts).data  == NULL,            "peek_at(5) past end is empty");
    STREAM_CHECK(ts.peek_at_method(-1, &ts).data == NULL,            "peek_at(-1) before start is empty");
    STREAM_CHECK(ts.pos == 0,                                        "peeking does not move pos");

    /* expect */
    STREAM_CHECK(ts.expect_method((Token){ NULL, 0, WORD }, &ts) == 1,       "expect matching type");
    STREAM_CHECK(ts.expect_method((Token){ NULL, 0, PIPE }, &ts) == 0,       "expect wrong type");
    STREAM_CHECK(ts.expect_method((Token){ "ls", 2, WORD }, &ts) == 1,       "expect matching type and text");
    STREAM_CHECK(ts.expect_method((Token){ "cd", 2, WORD }, &ts) == 0,       "expect matching type, wrong text");
    STREAM_CHECK(ts.pos == 0,                                                "expect does not consume");

    /* advance */
    ts.advance_method(&ts);
    STREAM_CHECK(ts.pos == 1,                                        "advance moves pos to 1");
    STREAM_CHECK(token_is(ts.peek_method(&ts), "-l", FLAG),          "peek after advance is \"-l\"");
    STREAM_CHECK(token_is(ts.peek_at_method(-1, &ts), "ls", WORD),   "peek_at(-1) looks back");
    STREAM_CHECK(ts.expect_method((Token){ NULL, 0, FLAG }, &ts) == 1, "expect follows pos");

    /* advance stops at the end and peek/expect then report nothing */
    for (int i = 0; i < 10; i++) ts.advance_method(&ts);
    STREAM_CHECK(ts.pos == ts.token_count,                           "advance stops at token_count");
    STREAM_CHECK(ts.peek_method(&ts).data == NULL,                   "peek at end is empty");
    STREAM_CHECK(ts.expect_method((Token){ NULL, 0, WORD }, &ts) == 0, "expect at end fails");

    free_tokenstream(&ts);

    /* empty stream: methods must not crash */
    TokenStream empty = {0};
    char empty_buf[1] = "";

    if (Lexer(empty_buf, &empty, TokenTypes) == 0){
        empty.advance_method(&empty);
        STREAM_CHECK(empty.pos == 0,                                 "advance on empty stream stays at 0");
        STREAM_CHECK(empty.peek_method(&empty).data == NULL,         "peek on empty stream is empty");
        STREAM_CHECK(empty.expect_method((Token){ NULL, 0, WORD }, &empty) == 0, "expect on empty stream fails");
    } else {
        printf("  FAIL [%s] Lexer failed on empty input\n", name);
        failures++;
    }
    free_tokenstream(&empty);

    if (failures == 0) printf("  ok   [%s] (%d checks)\n", name, total_checks);
    return failures;
}

int run_lexer_tests(void){
    int failed = 0;
    int total  = 0;

    printf("Running Lexer unit tests...\n");

    LEXER_CASE("single word",       "ls",                   {"ls", WORD});
    LEXER_CASE("several words",     "echo hello world",     {"echo", WORD}, {"hello", WORD}, {"world", WORD});
    LEXER_CASE("flag short",        "-l",                   {"-l", FLAG});
    LEXER_CASE("flag long",         "--help",               {"--help", FLAG});
    LEXER_CASE("pipe",              "|",                    {"|", PIPE});  
    LEXER_CASE("absolute path",     "/usr/bin",             {"/usr/bin", PATH});
    LEXER_CASE("relative path",     "./a.out",              {"./a.out", PATH});
    LEXER_CASE("home path",         "~",                    {"~", PATH});
    LEXER_CASE("integer",           "42",                   {"42", INT});
    LEXER_CASE("reference",         "$HOME",                {"$HOME", REFERENCE});
    LEXER_CASE("float",             "3.14",                 {"3.14", FLOAT});   
    LEXER_CASE("assign",            "export $HOME = 4",     {"export", WORD}, {"$HOME", REFERENCE}, {"=", ASSIGN}, {"4", INT});
    LEXER_CASE("char",              "'a'",                  {"'a'", CHAR});
    LEXER_CASE("extra spaces",      "  ls   -l  ",          {"ls", WORD}, {"-l", FLAG});
    LEXER_CASE("unknown",           "@",                    {"@", UNKNOWN});
    failed += run_lexer_case("empty input", "", NULL, 0); total++;      
    LEXER_CASE("pipeline",          "ls -l | grep foo",
               {"ls", WORD}, {"-l", FLAG}, {"|", PIPE}, {"grep", WORD}, {"foo", WORD});

    failed += run_stream_methods_test(); total++;

    printf("Lexer tests: %d case(s), %d failed check(s)\n", total, failed);

    return failed;
}

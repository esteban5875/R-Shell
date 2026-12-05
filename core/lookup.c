#include "../header/lookup.h"

extern int parse_echo(const char* data, Command* out);
extern int exec_echo(const Command* in);

const Command_Lookup Lookup_Table[] = {
    {ECHO, 1, parse_echo, exec_echo}
};


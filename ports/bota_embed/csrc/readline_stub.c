#include "py/mpstate.h"
#include "py/objstr.h"
#include "shared/readline/readline.h"

void readline_init0(void) {
}

int readline(vstr_t *line, const char *prompt) {
    (void)line;
    (void)prompt;
    return CHAR_CTRL_D;
}

void readline_push_history(const char *line) {
    (void)line;
}

void readline_init(vstr_t *line, const char *prompt) {
    (void)line;
    (void)prompt;
}

void readline_note_newline(const char *prompt) {
    (void)prompt;
}

int readline_process_char(int c) {
    return c;
}

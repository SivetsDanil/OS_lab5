#include <unistd.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include "common.h"

void put_str(int fd, const char* s) {
    size_t len = 0;
    while (s[len]) len++;
    while (len) {
        ssize_t n = write(fd, s, len);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) _exit(1);
        s += n;
        len -= (size_t)n;
    }
}

void put_num(int n) {
    char buf[sizeof(int) * CHAR_BIT + 2];
    size_t pos = sizeof(buf);
    buf[--pos] = '\0';
    buf[--pos] = '\n';
    do {
        buf[--pos] = (char)('0' + n % 10);
        n /= 10;
    } while (n);
    put_str(1, buf + pos);
}

int put_result(char* s) {
    if (!s) {
        put_str(2, "translation: out of memory\n");
        return -1;
    }
    put_str(1, s);
    put_str(1, "\n");
    free(s);
    return 0;
}

static int number(char** p, long* value) {
    char* end;
    errno = 0;
    *value = strtol(*p, &end, 10);
    if (end == *p || errno == ERANGE) return 0;
    if (*end && !isspace((unsigned char)*end)) return 0;
    *p = end;
    return 1;
}

static int parse(char* line, command_t* cmd) {
    long kind;
    if (!number(&line, &kind) || kind < 0 || kind > 2) return 0;
    cmd->kind = (int)kind;
    if (kind && !number(&line, &cmd->a)) return 0;
    if (kind == 1) {
        if (!number(&line, &cmd->b)) return 0;
        if (cmd->a < 1 || cmd->a > INT_MAX || cmd->b < 1 || cmd->b > INT_MAX) return 0;
    }
    while (isspace((unsigned char)*line)) line++;
    return *line == '\0';
}

int next_command(command_t* cmd) {
    for (;;) {
        char line[256], c;
        size_t len = 0;
        int bad = 0;
        ssize_t n;
        for (;;) {
            n = read(0, &c, 1);
            if (n < 0 && errno == EINTR) continue;
            if (n < 0) {
                put_str(2, "read failed\n");
                return -1;
            }
            if (n == 0 || c == '\n') break;
            if (!c || len == sizeof(line) - 1) bad = 1;
            else line[len++] = c;
        }
        if (!n && !len && !bad) return 0;
        line[len] = '\0';
        if (!bad && parse(line, cmd)) return 1;
        put_str(2, "expected: 0 | 1 A B (positive int) | 2 x (long)\n");
    }
}

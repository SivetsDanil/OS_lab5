#ifndef COMMON_H
#define COMMON_H

typedef struct {
    int kind;
    long a;
    long b;
} command_t;

int next_command(command_t* cmd);
void put_str(int fd, const char* s);
void put_num(int n);
int put_result(char* s);

#endif

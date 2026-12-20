#include "contract.h"
#include "common.h"

int main(void) {
    command_t cmd;
    int rc;
    while ((rc = next_command(&cmd)) > 0) {
        if (cmd.kind == 0) put_str(2, "switch available in program2 only\n");
        if (cmd.kind == 1) put_num(GCF((int)cmd.a, (int)cmd.b));
        if (cmd.kind == 2 && put_result(translation(cmd.a)) < 0) return 1;
    }
    return rc < 0;
}

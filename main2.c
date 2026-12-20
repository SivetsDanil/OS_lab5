#include <dlfcn.h>
#include <stddef.h>
#include "common.h"

typedef struct {
    void* handle;
    int (*gcf)(int, int);
    char* (*translate)(long);
} library_t;

static const char* paths[] = { "./libimpl1.so", "./libimpl2.so" };

static void loader_error(const char* msg) {
    put_str(2, msg);
    put_str(2, "\n");
}

static int load(int id, library_t* lib) {
    lib->handle = dlopen(paths[id], RTLD_NOW | RTLD_LOCAL);
    if (!lib->handle) {
        loader_error(dlerror());
        return -1;
    }
    dlerror();
    lib->gcf = (int (*)(int, int))dlsym(lib->handle, "GCF");
    const char* err = dlerror();
    if (!err) {
        lib->translate = (char* (*)(long))dlsym(lib->handle, "translation");
        err = dlerror();
    }
    if (err) {
        loader_error(err);
        dlclose(lib->handle);
        return -1;
    }
    return 0;
}

int main(void) {
    library_t lib;
    int id = 0, rc;
    if (load(id, &lib) < 0) return 1;
    command_t cmd;
    while ((rc = next_command(&cmd)) > 0) {
        if (cmd.kind == 0) {
            library_t next;
            if (load(1 - id, &next) < 0) continue;
            if (dlclose(lib.handle) != 0) {
                loader_error(dlerror());
                dlclose(next.handle);
                return 1;
            }
            lib = next;
            id = 1 - id;
            put_str(1, id ? "library: 2\n" : "library: 1\n");
        }
        if (cmd.kind == 1) put_num(lib.gcf((int)cmd.a, (int)cmd.b));
        if (cmd.kind == 2 && put_result(lib.translate(cmd.a)) < 0) {
            rc = -1;
            break;
        }
    }
    if (dlclose(lib.handle) != 0) {
        loader_error(dlerror());
        return 1;
    }
    return rc < 0;
}

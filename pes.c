#include "pes.h"
#include "index.h"
#include "commit.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

int cmd_init() {
    mkdir(".pes", 0755);
    mkdir(".pes/objects", 0755);
    mkdir(".pes/refs", 0755);
    mkdir(".pes/refs/heads", 0755);

    FILE *fp = fopen(".pes/HEAD", "w");
    if (fp) fclose(fp);

    printf("Initialized empty PES repository in .pes/\n");
    return 0;
}

int cmd_add(int argc, char *argv[]) {
    if (argc < 2) return -1;

    Index index;
    index_load(&index);
    index_add(&index, argv[1]);
    index_save(&index);

    return 0;
}

int cmd_commit(int argc, char *argv[]) {
    if (argc < 3) return -1;

    ObjectID id;

    if (commit_create(argv[2], &id) != 0) {
        fprintf(stderr, "commit failed\n");
        return -1;
    }

    return 0;
}

int cmd_log() {
    return commit_walk(NULL, NULL);
}

int main(int argc, char *argv[]) {

    if (argc < 2) return -1;

    if (strcmp(argv[1], "init") == 0) return cmd_init();
    if (strcmp(argv[1], "add") == 0) return cmd_add(argc - 1, &argv[1]);
    if (strcmp(argv[1], "commit") == 0) return cmd_commit(argc - 1, &argv[1]);
    if (strcmp(argv[1], "log") == 0) return cmd_log();

    return 0;
}

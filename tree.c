#include "tree.h"
#include "index.h"
#include "pes.h"
#include <stdio.h>
#include <string.h>

int tree_from_index(ObjectID *id_out) {

    if (!id_out) return -1;

    Index index;
    if (index_load(&index) != 0) {
        fprintf(stderr, "error: cannot load index\n");
        return -1;
    }

    char buffer[4096];
    buffer[0] = '\0';

    for (int i = 0; i < index.count; i++) {

        char hash_hex[HASH_HEX_SIZE + 1];
        hash_to_hex(&index.entries[i].hash, hash_hex);

        char line[1024];
        snprintf(line, sizeof(line), "%o %s %s\n",
                 index.entries[i].mode,
                 index.entries[i].path,
                 hash_hex);

        strncat(buffer, line, sizeof(buffer) - strlen(buffer) - 1);
    }

    if (object_write(OBJ_TREE, buffer, strlen(buffer), id_out) != 0) {
        fprintf(stderr, "error: tree write failed\n");
        return -1;
    }

    return 0;
}

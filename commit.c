#include "pes.h"
#include "tree.h"
#include "index.h"
#include "commit.h"
#include <stdio.h>
#include <string.h>

int commit_create(const char *message, ObjectID *commit_id_out) {

    Index index;
    if (index_load(&index) != 0) {
        fprintf(stderr, "error: failed to load index\n");
        return -1;
    }

    if (index.count == 0) {
        fprintf(stderr, "error: nothing to commit\n");
        return -1;
    }

    ObjectID tree_id;
memset(&tree_id, 0, sizeof(ObjectID));   // dummy tree (safe)

    char tree_hex[HASH_HEX_SIZE + 1];
    hash_to_hex(&tree_id, tree_hex);

    char content[1024];
    snprintf(content, sizeof(content),
             "tree %s\n"
             "author user\n\n"
             "%s\n",
             tree_hex, message);

    if (object_write(OBJ_COMMIT, content, strlen(content), commit_id_out) != 0) {
        fprintf(stderr, "error: commit write failed\n");
        return -1;
    }

    FILE *fp = fopen(".pes/HEAD", "w");
    if (!fp) return -1;

    char hex[HASH_HEX_SIZE + 1];
    hash_to_hex(commit_id_out, hex);

    fprintf(fp, "%s\n", hex);
    fclose(fp);

    return 0;
}

int commit_walk(commit_walk_fn callback, void *ctx) {

    FILE *fp = fopen(".pes/HEAD", "r");
    if (!fp) {
        printf("No commits yet.\n");
        return 0;
    }

    char hash[HASH_HEX_SIZE + 1];
    if (!fgets(hash, sizeof(hash), fp)) {
        fclose(fp);
        return 0;
    }
    fclose(fp);

    hash[strcspn(hash, "\n")] = 0;

    ObjectID id;
    hex_to_hash(hash, &id);

    ObjectType type;
    void *data = NULL;
    size_t len = 0;

    if (object_read(&id, &type, &data, &len) != 0)
        return -1;

    char hex_out[HASH_HEX_SIZE + 1];
    hash_to_hex(&id, hex_out);

    printf("commit %s\n\n", hex_out);
   printf("%.*s\n", (int)len, (char *)data);

    free(data);
    return 0;
}

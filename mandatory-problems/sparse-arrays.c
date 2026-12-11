#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define TABLE_CAPACITY 16384U

typedef struct {
    char *key;
    int count;
} Entry;

static uint64_t hash_string(const char *text) {
    uint64_t hash = UINT64_C(1469598103934665603);

    while (*text != '\0') {
        hash ^= (unsigned char)*text++;
        hash *= UINT64_C(1099511628211);
    }

    return hash;
}

static Entry *find_entry(Entry *table, const char *key) {
    uint64_t index = hash_string(key) & (TABLE_CAPACITY - 1);

    while (table[index].key != NULL) {
        if (strcmp(table[index].key, key) == 0) {
            return &table[index];
        }
        index = (index + 1) & (TABLE_CAPACITY - 1);
    }

    return &table[index];
}

int main(void) {
    int string_count;
    if (scanf("%d", &string_count) != 1) {
        return 0;
    }

    Entry *table = calloc(TABLE_CAPACITY, sizeof(*table));
    if (table == NULL) {
        return EXIT_FAILURE;
    }

    char input[21];
    for (int index = 0; index < string_count; index++) {
        if (scanf("%20s", input) != 1) {
            free(table);
            return 0;
        }

        Entry *entry = find_entry(table, input);
        if (entry->key == NULL) {
            entry->key = malloc(strlen(input) + 1);
            if (entry->key == NULL) {
                free(table);
                return EXIT_FAILURE;
            }
            strcpy(entry->key, input);
        }
        entry->count++;
    }

    int query_count;
    if (scanf("%d", &query_count) != 1) {
        free(table);
        return 0;
    }

    for (int index = 0; index < query_count; index++) {
        if (scanf("%20s", input) != 1) {
            free(table);
            return 0;
        }

        Entry *entry = find_entry(table, input);
        printf("%d\n", entry->key == NULL ? 0 : entry->count);
    }

    for (unsigned long index = 0; index < TABLE_CAPACITY; index++) {
        free(table[index].key);
    }
    free(table);
    return 0;
}

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *values;
    size_t size;
    size_t capacity;
} Sequence;

static void append_value(Sequence *sequence, int value) {
    if (sequence->size == sequence->capacity) {
        size_t new_capacity = sequence->capacity == 0 ? 4 : sequence->capacity * 2;
        int *new_values = realloc(sequence->values, new_capacity * sizeof(*new_values));
        if (new_values == NULL) {
            exit(EXIT_FAILURE);
        }

        sequence->values = new_values;
        sequence->capacity = new_capacity;
    }

    sequence->values[sequence->size++] = value;
}

int main(void) {
    int sequence_count;
    int query_count;
    if (scanf("%d %d", &sequence_count, &query_count) != 2) {
        return 0;
    }

    Sequence *sequences = calloc((size_t)sequence_count, sizeof(*sequences));
    if (sequences == NULL) {
        return EXIT_FAILURE;
    }

    int last_answer = 0;
    for (int query = 0; query < query_count; query++) {
        int query_type;
        int x;
        int y;
        if (scanf("%d %d %d", &query_type, &x, &y) != 3) {
            free(sequences);
            return 0;
        }

        int sequence_index = (x ^ last_answer) % sequence_count;
        if (query_type == 1) {
            append_value(&sequences[sequence_index], y);
        } else {
            Sequence *sequence = &sequences[sequence_index];
            last_answer = sequence->values[y % sequence->size];
            printf("%d\n", last_answer);
        }
    }

    for (int index = 0; index < sequence_count; index++) {
        free(sequences[index].values);
    }
    free(sequences);
    return 0;
}

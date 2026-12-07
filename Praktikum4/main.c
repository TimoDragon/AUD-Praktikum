#include <stdio.h>
#include <stdlib.h>

struct Knoten {
    int key_count;
    int keys[3];
    struct Knoten* children[4];
};

void free_knoten(struct Knoten* knoten) {
    free(knoten);
}

struct Knoten* create_knoten();
void insert_key_into_knoten(struct Knoten* knoten, const int element);
void split_child(struct Knoten* parent, int i);
struct Knoten* insert(struct Knoten* knoten, int element);
void print_sorted(const struct Knoten* knoten);

int main() {
    srand(42);

    struct Knoten* knoten = create_knoten();
    for (int i = 0; i < 500; i++) {
        knoten = insert(knoten, rand() % 1000);
    }

    print_sorted(knoten);

    free_knoten(knoten);

    return 0;
}



struct Knoten* create_knoten() {
    struct Knoten* knoten = calloc(sizeof(struct Knoten), 1);
    return knoten;
}

void insert_key_into_knoten(struct Knoten* knoten, const int element) {
    if (knoten->key_count >= 3) {
        return;
    }

    int* keys = knoten->keys;
    int to_insert = knoten->key_count;
    for (int i = knoten->key_count; i > 0; i--) {
        if (keys[i-1] > element) {
            keys[i] = keys[i-1];
            to_insert = i-1;
        }
    }

    keys[to_insert] = element;
    knoten->key_count += 1;
}

void split_child(struct Knoten* parent, int i) {
    struct Knoten* new = create_knoten();

    struct Knoten* full = parent->children[i];
    insert_key_into_knoten(parent, full->keys[1]);
    insert_key_into_knoten(new, full->keys[2]);

    new->children[0] = full->children[2];
    new->children[1] = full->children[3];

    full->children[2] = NULL;
    full->children[3] = NULL;

    full->key_count = 1;

    for (int j = 3; j > i+1; j--) {
        parent->children[j] = parent->children[j-1];
    }
    parent->children[i+1] = new;
}

struct Knoten* insert(struct Knoten* root, int element) {
    struct Knoten* start = root;
    if (start->key_count == 3) {
        start = create_knoten();
        start->children[0] = root;
        split_child(start, 0);
    }

    struct Knoten* knoten = start;
    while (knoten->children[0] != NULL) {
        int i = 0;
        for (int j = 0; j < knoten->key_count; j++) {
            if (knoten->keys[j] < element) {
                i += 1;
            }
        }

        if (knoten->children[i]->key_count == 3) {
            split_child(knoten, i);
            i = 0;
            for (int j = 0; j < knoten->key_count; j++) {
                if (knoten->keys[j] < element) {
                    i += 1;
                }
            }
        }

        knoten = knoten->children[i];
    }

    insert_key_into_knoten(knoten, element);
    return start;
}

void print_sorted(const struct Knoten* knoten) {
    for (int i = 0; i < 4; i++) {
        if (knoten->children[i] != NULL) {
            print_sorted(knoten->children[i]);
        }

        if (knoten->key_count > i) {
            printf("%d\n", knoten->keys[i]);
        }
    }
}

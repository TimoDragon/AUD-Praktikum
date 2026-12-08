#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Node {
    int key_count;
    int keys[3];
    struct Node* children[4];
};

void free_tree(struct Node* node) {
    for (int i = 0; i < 4; i++) {
        if (node->children[i] != NULL) {
            free_tree(node->children[i]);
        }
    }

    free(node);
}

struct Node* create_node() {
    struct Node* node = calloc(sizeof(struct Node), 1);
    return node;
}

void insert_key_into_node(struct Node* node, const int element) {
    if (node->key_count >= 3) {
        return;
    }

    int* keys = node->keys;
    int to_insert = node->key_count;
    for (int i = node->key_count; i > 0; i--) {
        if (keys[i-1] > element) {
            keys[i] = keys[i-1];
            to_insert = i-1;
        }
    }

    keys[to_insert] = element;
    node->key_count += 1;
}

void split_child(struct Node* parent, int i) {
    struct Node* new = create_node();

    struct Node* full = parent->children[i];
    insert_key_into_node(parent, full->keys[1]);
    insert_key_into_node(new, full->keys[2]);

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

struct Node* insert(struct Node* root, int element) {
    struct Node* start = root;
    if (start->key_count == 3) {
        start = create_node();
        start->children[0] = root;
        split_child(start, 0);
    }

    struct Node* node = start;
    while (node->children[0] != NULL) {
        int i = 0;
        for (int j = 0; j < node->key_count; j++) {
            if (node->keys[j] < element) {
                i += 1;
            }
        }

        if (node->children[i]->key_count == 3) {
            split_child(node, i);
            i = 0;
            for (int j = 0; j < node->key_count; j++) {
                if (node->keys[j] < element) {
                    i += 1;
                }
            }
        }

        node = node->children[i];
    }

    insert_key_into_node(node, element);
    return start;
}

void print_sorted(const struct Node* node) {
    for (int i = 0; i < 4; i++) {
        if (node->children[i] != NULL) {
            print_sorted(node->children[i]);
        }

        if (node->key_count > i) {
            printf("%d ", node->keys[i]);
        }
    }
}

bool search(const struct Node* node, int element, int* vergleiche) {
    int j = 0;
    for (int i = 0; i < node->key_count; i++) {
        *vergleiche += 1;
        if (node->keys[i] == element) {
            return true;
        }

        *vergleiche += 1;
        if (node->keys[i] < element) {
            j += 1;
        } else {
            break;
        }
    }

    if (node->children[j] == NULL) {
        return false;
    }

    return search(node->children[j], element, vergleiche);
}

int height(const struct Node* node) {
    int counter = 0;
    while (node != NULL) {
        counter += 1;
        node = node->children[0];
    }

    return counter;
}

int count_nodes(const struct Node* node) {
    int counter = 0;
    for (int i = 0; i < 4; i++) {
        if (node->children[i] != NULL) {
            counter += count_nodes(node->children[i]);
        }
    }

    return counter + 1;
}

int main() {
    srand(time(NULL));

    struct Node* node = create_node();
    int counter = 0;
    while (counter != 500) {
        int tmp = 0;

        int num = rand() % 2000;
        if (search(node, num, &tmp) == 0) {
            node = insert(node, num);
            counter += 1;
        }
    }

    print_sorted(node);
    printf("\n");

    printf("Höhe: %d\n", height(node));
    printf("Knoten: %d\n", count_nodes(node));

    int input = 0;
    while (true) {
        printf("Gebe die zu suchende Zahl oder -1 zum Beenden ein: ");
        scanf("%d", &input);

        if (input == -1) {
            break;
        }

        int vergleiche = 0;
        printf("Gefunden: %d\n", search(node, input, &vergleiche));
        printf("Vergleiche: %d\n\n", vergleiche);
    }

    free_tree(node);

    return 0;
}

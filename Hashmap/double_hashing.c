
#include <stdio.h>
#include <stdlib.h>

#define INITIAL_CAPACITY 11

typedef enum {
    EMPTY,
    OCCUPIED,
    DELETED
} State;

typedef struct {
    int key;
    int value;
    State state;
} Entry;

typedef struct {
    Entry *entries;
    int capacity;
    int size;
    int deleted;
} HashMap;

int hashFunction(int key, int capacity) {
    int index = key % capacity;
    return index < 0 ? index + capacity : index;
}

int secondHashFunction(int key, int capacity) {
    int hash = hashFunction(key, capacity);
    return 1 + hash % (capacity - 1);
}

int nextPrime(int number) {
    while(1) {
        int prime = 1;

        if(number < 2) {
            prime = 0;
        }

        for(int i = 2; prime && i <= number / i; i++) {
            if(number % i == 0) {
                prime = 0;
            }
        }

        if(prime) {
            return number;
        }

        number++;
    }
}

int probeIndex(int key, int i, int capacity) {
    int hash1 = hashFunction(key, capacity);
    int hash2 = secondHashFunction(key, capacity);

    return (int)(((long long)hash1 + (long long)i * hash2) % capacity);
}

int findIndex(HashMap *map, int key) {
    for(int i = 0; i < map->capacity; i++) {
        int index = probeIndex(key, i, map->capacity);
        Entry *entry = &map->entries[index];

        if(entry->state == EMPTY) {
            return -1;
        }

        if(entry->state == OCCUPIED && entry->key == key) {
            return index;
        }
    }

    return -1;
}

int findInsertIndex(HashMap *map, int key) {
    int firstDeleted = -1;

    for(int i = 0; i < map->capacity; i++) {
        int index = probeIndex(key, i, map->capacity);
        Entry *entry = &map->entries[index];

        if(entry->state == OCCUPIED && entry->key == key) {
            return index;
        }

        if(entry->state == DELETED && firstDeleted == -1) {
            firstDeleted = index;
        }

        if(entry->state == EMPTY) {
            return firstDeleted != -1 ? firstDeleted : index;
        }
    }

    return firstDeleted;
}

int insertRaw(HashMap *map, int key, int value) {
    int index = findInsertIndex(map, key);

    if(index == -1) {
        return 0;
    }

    if(map->entries[index].state == DELETED) {
        map->deleted--;
    }

    map->entries[index].key = key;
    map->entries[index].value = value;
    map->entries[index].state = OCCUPIED;
    map->size++;

    return 1;
}

int rehash(HashMap *map) {
    int oldCapacity = map->capacity;
    int oldSize = map->size;
    int oldDeleted = map->deleted;
    Entry *oldEntries = map->entries;

    int newCapacity = nextPrime(oldCapacity * 2 + 1);
    Entry *newEntries = calloc(newCapacity, sizeof(Entry));

    if(newEntries == NULL) {
        printf("Memory allocation failed.\n");
        return 0;
    }

    map->entries = newEntries;
    map->capacity = newCapacity;
    map->size = 0;
    map->deleted = 0;

    for(int i = 0; i < oldCapacity; i++) {
        if(oldEntries[i].state == OCCUPIED) {
            if(!insertRaw(map, oldEntries[i].key, oldEntries[i].value)) {
                free(newEntries);
                map->entries = oldEntries;
                map->capacity = oldCapacity;
                map->size = oldSize;
                map->deleted = oldDeleted;
                return 0;
            }
        }
    }

    free(oldEntries);
    printf("Resized to capacity %d.\n", newCapacity);
    return 1;
}

void insert(HashMap *map, int key, int value) {
    int index = findIndex(map, key);

    if(index != -1) {
        map->entries[index].value = value;
        printf("Value updated.\n");
        return;
    }

    if((map->size + map->deleted + 1) * 2 >= map->capacity) {
        if(!rehash(map)) {
            return;
        }
    }

    if(insertRaw(map, key, value)) {
        printf("Inserted successfully.\n");
    } else {
        printf("Insertion failed.\n");
    }
}

void search(HashMap *map, int key) {
    int index = findIndex(map, key);

    if(index == -1) {
        printf("Key not found.\n");
        return;
    }

    printf("Key: %d, Value: %d\n",
           map->entries[index].key,
           map->entries[index].value);
}

void deleteKey(HashMap *map, int key) {
    int index = findIndex(map, key);

    if(index == -1) {
        printf("Key not found.\n");
        return;
    }

    map->entries[index].state = DELETED;
    map->size--;
    map->deleted++;

    printf("Deleted successfully.\n");
}

void display(HashMap *map) {
    for(int i = 0; i < map->capacity; i++) {
        printf("[%d] : ", i);

        if(map->entries[i].state == EMPTY) {
            printf("EMPTY");
        } else if(map->entries[i].state == DELETED) {
            printf("DELETED");
        } else {
            printf("(%d, %d)",
                   map->entries[i].key,
                   map->entries[i].value);
        }

        printf("\n");
    }
}

void displayLoadFactor(HashMap *map) {
    printf("Size: %d\n", map->size);
    printf("Capacity: %d\n", map->capacity);
    printf("Deleted: %d\n", map->deleted);
    printf("Load Factor: %.2f\n",
           (double)map->size / map->capacity);
}

int initialize(HashMap *map) {
    map->entries = calloc(INITIAL_CAPACITY, sizeof(Entry));

    if(map->entries == NULL) {
        return 0;
    }

    map->capacity = INITIAL_CAPACITY;
    map->size = 0;
    map->deleted = 0;

    return 1;
}

void freeHashMap(HashMap *map) {
    free(map->entries);
    map->entries = NULL;
}

int main() {
    HashMap map;
    int choice, key, value;

    if(!initialize(&map)) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    while(1) {
        printf("\n--- DOUBLE HASHING ---\n");
        printf("1. Insert\n2. Search\n3. Update\n4. Delete\n");
        printf("5. Display\n6. Load Factor\n7. Exit\n");
        printf("Enter choice: ");

        if(scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            break;
        }

        switch(choice) {
            case 1:
            case 3:
                printf("Enter key and value: ");
                if(scanf("%d %d", &key, &value) != 2) {
                    printf("Invalid input.\n");
                    freeHashMap(&map);
                    return 1;
                }
                insert(&map, key, value);
                break;

            case 2:
                printf("Enter key: ");
                if(scanf("%d", &key) != 1) {
                    printf("Invalid input.\n");
                    freeHashMap(&map);
                    return 1;
                }
                search(&map, key);
                break;

            case 4:
                printf("Enter key: ");
                if(scanf("%d", &key) != 1) {
                    printf("Invalid input.\n");
                    freeHashMap(&map);
                    return 1;
                }
                deleteKey(&map, key);
                break;

            case 5:
                display(&map);
                break;

            case 6:
                displayLoadFactor(&map);
                break;

            case 7:
                freeHashMap(&map);
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }

    freeHashMap(&map);
    return 0;
}

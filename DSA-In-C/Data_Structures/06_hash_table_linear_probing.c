/* Integer hash table with open addressing and linear probing.
 * Average insert/search/delete are O(1) at a moderate load factor; worst O(n).
 * DELETED slots are tombstones: search must pass them but may stop at EMPTY.
 */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define TABLE_CAPACITY 11

typedef enum { EMPTY, OCCUPIED, DELETED } SlotState;
typedef struct {
    int key;
    SlotState state;
} Slot;
typedef struct { Slot slots[TABLE_CAPACITY]; } HashTable;

static size_t hash_index(int key) {
    /* Convert before modulo so negative keys also map to a valid index. */
    long long value = key;
    long long remainder = value % TABLE_CAPACITY;
    if (remainder < 0) remainder += TABLE_CAPACITY;
    return (size_t)remainder;
}

static void hash_init(HashTable *table) {
    for (size_t i = 0; i < TABLE_CAPACITY; ++i) table->slots[i].state = EMPTY;
}

static bool hash_insert(HashTable *table, int key) {
    size_t first_deleted = TABLE_CAPACITY;
    size_t start = hash_index(key);
    for (size_t step = 0; step < TABLE_CAPACITY; ++step) {
        size_t index = (start + step) % TABLE_CAPACITY;
        Slot *slot = &table->slots[index];
        if (slot->state == OCCUPIED && slot->key == key) return false;
        if (slot->state == DELETED && first_deleted == TABLE_CAPACITY)
            first_deleted = index;
        if (slot->state == EMPTY) {
            size_t destination = first_deleted == TABLE_CAPACITY ? index : first_deleted;
            table->slots[destination].key = key;
            table->slots[destination].state = OCCUPIED;
            return true;
        }
    }
    if (first_deleted != TABLE_CAPACITY) {
        table->slots[first_deleted].key = key;
        table->slots[first_deleted].state = OCCUPIED;
        return true;
    }
    return false;                                    /* table is full */
}

static bool hash_contains(const HashTable *table, int key) {
    size_t start = hash_index(key);
    for (size_t step = 0; step < TABLE_CAPACITY; ++step) {
        const Slot *slot = &table->slots[(start + step) % TABLE_CAPACITY];
        if (slot->state == EMPTY) return false;
        if (slot->state == OCCUPIED && slot->key == key) return true;
    }
    return false;
}

static bool hash_remove(HashTable *table, int key) {
    size_t start = hash_index(key);
    for (size_t step = 0; step < TABLE_CAPACITY; ++step) {
        Slot *slot = &table->slots[(start + step) % TABLE_CAPACITY];
        if (slot->state == EMPTY) return false;
        if (slot->state == OCCUPIED && slot->key == key) {
            slot->state = DELETED;                   /* preserve probe chain */
            return true;
        }
    }
    return false;
}

int main(void) {
    HashTable table;
    hash_init(&table);
    assert(hash_insert(&table, 1));
    assert(hash_insert(&table, 12));                 /* same initial bucket */
    assert(hash_insert(&table, -5));
    assert(!hash_insert(&table, 12));                /* duplicate key */
    assert(hash_contains(&table, 1) && hash_contains(&table, 12));
    assert(hash_remove(&table, 1));
    assert(hash_contains(&table, 12));               /* tombstone must not hide it */
    assert(!hash_contains(&table, 1));
    assert(hash_insert(&table, 23));                 /* reuse a deleted slot */
    assert(hash_contains(&table, 23));
    assert(!hash_remove(&table, 999));
    puts("Hash-table tests passed (linear probing and tombstones).");
    return 0;
}

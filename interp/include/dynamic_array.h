#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stdint.h>
#include <stdlib.h>

#define DEFINE_DYNARRAY(name, T)                                                 \
    typedef struct {                                                             \
        T*        items;                                                         \
        uint64_t  capacity;                                                      \
        uint64_t  num_items;                                                     \
        uint64_t  inc_size;                                                      \
    } DynArray_##name;                                                           \

#define FORWARD_DYNARRAY(name,T)                                          \
    void add_##T##_to_array(DynArray_##name* array, T item);              \
    DynArray_##name* name##_array_create(uint64_t starting_size);         \
    void name##_array_destroy(DynArray_##name* array);                    \

#define IMPL_DYNARRAY(name,T)                                                    \
    void add_##T##_to_array(DynArray_##name* array, T item) {                    \
        if (array->num_items == array->capacity) {                               \
            uint64_t new_capacity = array->capacity + array->inc_size;           \
            T* new_items = realloc(array->items, sizeof(T) * new_capacity);      \
            if (new_items == NULL) {                                             \
                perror("failed to realloc larger item dynamic array");           \
                exit(71);                                                        \
            } else {                                                             \
                array->items = new_items;                                        \
                array->capacity = new_capacity;                                  \
            }                                                                    \
        }                                                                        \
        array->items[array->num_items++] = item;                                 \
    }                                                                            \
                                                                                 \
    DynArray_##name* name##_array_create(uint64_t starting_size) {               \
        DynArray_##name* array = malloc(sizeof(DynArray_##name));                \
        if (array == NULL) {                                                     \
            perror("failed to alloc dynamic array struct");                      \
            exit(71);                                                            \
        } else {                                                                 \
            array->capacity = starting_size;                                     \
            array->inc_size = starting_size;                                     \
            array->num_items = 0;                                                \
            array->items = malloc(sizeof(T) * starting_size);                    \
            if (array->items == NULL) {                                          \
                free(array);                                                     \
                perror("failed to alloc dynamic array items");                   \
                exit(71);                                                        \
            }                                                                    \
        }                                                                        \
        return array;                                                            \
    }                                                                            \
                                                                                 \
    void name##_array_destroy(DynArray_##name* array) {                          \
        free(array->items);                                                      \
        free(array);                                                             \
    }

#endif
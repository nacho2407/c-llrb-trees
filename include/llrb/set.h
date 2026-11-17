#ifndef LLRB_SET_H
#define LLRB_SET_H

#include <stdio.h>
#include <stdlib.h>

#define LLRB_SET_VERSION "0.0.1"

#ifndef LLRB_TREE
#define LLRB_TREE

/* llrb_set_node color */
#define LLRB_RED 1
#define LLRB_BLACK 0

#define LLRB_INITIAL_CAPACITY 128

#define LLRB_END_OF_ITER ((void*) 0)

/* llrb_set_iter direction */
#define LLRB_FORWARD 1
#define LLRB_REVERSE 0
#endif

// will be documented
#define LLRB_SET_DECLARE(name, T)                                                                   \
    typedef struct llrb_set_node_##name                                                             \
    {                                                                                               \
        int color;                                                                                  \
                                                                                                    \
        T data;                                                                                     \
                                                                                                    \
        struct llrb_set_node_##name* left;                                                          \
        struct llrb_set_node_##name* right;                                                         \
    } llrb_set_node_##name;                                                                         \
                                                                                                    \
    typedef struct llrb_set_##name                                                                  \
    {                                                                                               \
        llrb_set_node_##name* root;                                                                 \
                                                                                                    \
        unsigned int size;                                                                          \
                                                                                                    \
        int (*compare)(const void*, const void*);                                                   \
        void (*free_data)(void*);                                                                   \
    } llrb_set_##name;                                                                              \
                                                                                                    \
    typedef struct llrb_set_iter_##name                                                             \
    {                                                                                               \
        llrb_set_node_##name** stack;                                                               \
                                                                                                    \
        unsigned int current;                                                                       \
        unsigned int capacity;                                                                      \
                                                                                                    \
        int direction;                                                                              \
                                                                                                    \
        int (*compare)(const void*, const void*);                                                   \
    } llrb_set_iter_##name;                                                                         \
                                                                                                    \
    int llrb_set_init_##name(llrb_set_##name* s, int (*compare)(const void*, const void*),          \
            void (*free_data)(void*));                                                              \
    void llrb_set_free_##name(llrb_set_##name* s);                                                  \
    void llrb_set_insert_##name(llrb_set_##name* s, T data);                                        \
    llrb_set_iter_##name* llrb_set_erase_##name(llrb_set_##name* s, llrb_set_iter_##name* i);       \
    void llrb_set_clear_##name(llrb_set_##name* s);                                                 \
    llrb_set_iter_##name* llrb_set_find_##name(const llrb_set_##name* s, const T data);             \
    T* llrb_set_min_##name(const llrb_set_##name* s);                                               \
    T* llrb_set_max_##name(const llrb_set_##name* s);                                               \
    int llrb_set_contains_##name(const llrb_set_##name* s, const T data);                           \
    int llrb_set_size_##name(const llrb_set_##name* s);                                             \
    int llrb_set_empty_##name(const llrb_set_##name* s);                                            \
    llrb_set_iter_##name* llrb_set_begin_##name(const llrb_set_##name* s);                          \
    llrb_set_iter_##name* llrb_set_rbegin_##name(const llrb_set_##name* s);                         \
    void llrb_set_free_iter_##name(llrb_set_iter_##name* i);                                        \
    T* llrb_set_current_##name(llrb_set_iter_##name* i);                                            \
    int llrb_set_has_next_##name(llrb_set_iter_##name* i);                                          \
    T* llrb_set_next_##name(llrb_set_iter_##name* i);

#define llrb_set_foreach(name, iter, key)                                                           \
    for(key = *llrb_set_next_##name(iter); llrb_set_has_next_##name(iter);                          \
            key = *llrb_set_next_##name(iter))

LLRB_SET_DECLARE(i, int)
LLRB_SET_DECLARE(u, unsigned int)
LLRB_SET_DECLARE(ll, long long int)
LLRB_SET_DECLARE(f, float)
LLRB_SET_DECLARE(d, double)
LLRB_SET_DECLARE(c, char)
LLRB_SET_DECLARE(s, char*)
LLRB_SET_DECLARE(v, void*)
#endif

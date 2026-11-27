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

#define LLRB_SET_DEFINE(name, T)                                                                    \
    static llrb_set_node_##name* llrb_set_get_node_##name(T data);                                  \
    static void llrb_set_free_node_##name(llrb_set_node_##name* n, void (*free_data)(void*));       \
    static int llrb_set_is_red_##name(const llrb_set_node_##name* n);                               \
    static llrb_set_node_##name* llrb_set_rotate_left_##name(llrb_set_node_##name* n);              \
    static void llrb_set_change_color_##name(llrb_set_node_##name* first,                           \
            llrb_set_node_##name* second);                                                          \
    static llrb_set_node_##name* llrb_set_lean_left_##name(llrb_set_node_##name* n);                \
    static llrb_set_node_##name* llrb_set_rotate_right_##name(llrb_set_node_##name* n);             \
    static llrb_set_node_##name* llrb_set_lean_right_##name(llrb_set_node_##name* n);               \
    static llrb_set_node_##name* llrb_set_flip_color_##name(llrb_set_node_##name* n);               \
    static llrb_set_node_##name* llrb_set_adjust_##name(llrb_set_node_##name* n);                   \
    static llrb_set_node_##name* llrb_set_insert_node_##name(llrb_set_node_##name* n,               \
            llrb_set_node_##name* new_node, int (*compare)(const void*, const void*));              \
    static llrb_set_node_##name* llrb_set_move_red_left_##name(llrb_set_node_##name* n);            \
    static llrb_set_node_##name* llrb_set_move_red_right_##name(llrb_set_node_##name* n);           \
    static llrb_set_node_##name* llrb_set_find_node_##name(llrb_set_node_##name* n, const T target, \
            int (*compare)(const void*, const void*));                                              \
    static llrb_set_node_##name* llrb_set_get_min_##name(llrb_set_node_##name* n);                  \
    static llrb_set_node_##name* llrb_set_erase_min_##name(llrb_set_node_##name* n,                 \
            void (*free_data)(void*));                                                              \
    static llrb_set_node_##name* llrb_set_erase_node_##name(llrb_set_node_##name* n,                \
            const T target, int (*compare)(const void*, const void*),                               \
            void (*free_data)(void*));                                                              \
    static llrb_set_node_##name* llrb_set_get_max_##name(llrb_set_node_##name* n);                  \
    static void llrb_set_resize_stack_##name(llrb_set_iter_##name* i);                              \
    static void llrb_set_insert_stack_##name(llrb_set_iter_##name* i, llrb_set_node_##name* root,   \
            llrb_set_node_##name* n);                                                               \
                                                                                                    \
    static int llrb_set_insert_flag_##name = 0;                                                     \
    static int llrb_set_erase_flag_##name = 0;                                                      \
                                                                                                    \
    int llrb_set_init_##name(llrb_set_##name* s, int (*compare)(const void*, const void*),          \
            void (*free_data)(void*))                                                               \
    {                                                                                               \
        if(!s) {                                                                                    \
            return 0;                                                                               \
        }                                                                                           \
                                                                                                    \
        s->root = NULL;                                                                             \
        s->size = 0;                                                                                \
        s->compare = compare;                                                                       \
        s->free_data = free_data;                                                                   \
                                                                                                    \
        return 1;                                                                                   \
    }                                                                                               \
                                                                                                    \
    void llrb_set_free_##name(llrb_set_##name* s)                                                   \
    {                                                                                               \
        if(!s || s->size == 0) {                                                                    \
            return;                                                                                 \
        }                                                                                           \
                                                                                                    \
        llrb_set_free_node_##name(s->root, s->free_data);                                           \
                                                                                                    \
        free(s);                                                                                    \
    }                                                                                               \
                                                                                                    \
    void llrb_set_insert_##name(llrb_set_##name* s, T data)                                         \
    {                                                                                               \
        if(!s) {                                                                                    \
            return;                                                                                 \
        }                                                                                           \
                                                                                                    \
        llrb_set_node_##name* new_node = llrb_set_get_node_##name(data);                            \
                                                                                                    \
        if(!new_node) {                                                                             \
            return;                                                                                 \
        }                                                                                           \
                                                                                                    \
        s->root = llrb_set_insert_node_##name(s->root, new_node, s->compare);                       \
        s->root->color = LLRB_BLACK;                                                                \
                                                                                                    \
        if(llrb_set_insert_flag_##name) {                                                           \
            s->size++;                                                                              \
                                                                                                    \
            llrb_set_insert_flag_##name = 0;                                                        \
        }                                                                                           \
    }                                                                                               \
                                                                                                    \
    llrb_set_iter_##name* llrb_set_erase_##name(llrb_set_##name* s, llrb_set_iter_##name* i)        \
    {                                                                                               \
        if(!s || !i) {                                                                              \
            return i;                                                                               \
        }                                                                                           \
                                                                                                    \
        if(s->size == 0) {                                                                          \
            return i;                                                                               \
        }                                                                                           \
                                                                                                    \
        T* target = llrb_set_next_##name(i);                                                        \
                                                                                                    \
        if(!target) {                                                                               \
            return i;                                                                               \
        }                                                                                           \
                                                                                                    \
        s->root = llrb_set_erase_node_##name(s->root, *target, s->compare, s->free_data);           \
                                                                                                    \
        if(s->root) {                                                                               \
            s->root->color = LLRB_BLACK;                                                            \
        }                                                                                           \
                                                                                                    \
        if(llrb_set_erase_flag_##name) {                                                            \
            s->size--;                                                                              \
                                                                                                    \
            llrb_set_erase_flag_##name = 0;                                                         \
        }                                                                                           \
                                                                                                    \
        llrb_set_iter_##name* ret = LLRB_END_OF_ITER;                                               \
                                                                                                    \
        T* new_begin = llrb_set_current_##name(i);                                                  \
        if(new_begin) {                                                                             \
            ret = llrb_set_find_##name(s, *llrb_set_current_##name(i));                             \
            ret->direction = i->direction;                                                          \
        }                                                                                           \
                                                                                                    \
        llrb_set_free_iter_##name(i);                                                               \
                                                                                                    \
        return ret;                                                                                 \
    }                                                                                               \
                                                                                                    \
    void llrb_set_clear_##name(llrb_set_##name* s)                                                  \
    {                                                                                               \
        if(!s) {                                                                                    \
            return;                                                                                 \
        }                                                                                           \
                                                                                                    \
        if(s->size == 0) {                                                                          \
            return;                                                                                 \
        }                                                                                           \
                                                                                                    \
        llrb_set_free_node_##name(s->root, s->free_data);                                           \
        s->root = NULL;                                                                             \
        s->size = 0;                                                                                \
    }                                                                                               \
                                                                                                    \
    llrb_set_iter_##name* llrb_set_find_##name(const llrb_set_##name* s, const T data)              \
    {                                                                                               \
        if(!s || s->size == 0) {                                                                    \
            return LLRB_END_OF_ITER;                                                                \
        }                                                                                           \
                                                                                                    \
        llrb_set_node_##name* n = llrb_set_find_node_##name(s->root, data, s->compare);             \
                                                                                                    \
        if(!n) {                                                                                    \
            return LLRB_END_OF_ITER;                                                                \
        }                                                                                           \
                                                                                                    \
        llrb_set_iter_##name* i = (llrb_set_iter_##name*) malloc(sizeof(llrb_set_iter_##name));     \
                                                                                                    \
        if(!i) {                                                                                    \
            perror("iter allocation failed");                                                       \
                                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        i->capacity = LLRB_INITIAL_CAPACITY;                                                        \
        i->stack = (llrb_set_node_##name**)                                                         \
                malloc(sizeof(llrb_set_node_##name*) * LLRB_INITIAL_CAPACITY);                      \
                                                                                                    \
        if(!i->stack) {                                                                             \
            perror("iter stack allocation failed");                                                 \
                                                                                                    \
            free(i);                                                                                \
                                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        i->current = 0;                                                                             \
        i->direction = LLRB_FORWARD;                                                                \
        i->compare = s->compare;                                                                    \
                                                                                                    \
        llrb_set_insert_stack_##name(i, s->root, n);                                                \
                                                                                                    \
        return i;                                                                                   \
    }                                                                                               \
                                                                                                    \
    T* llrb_set_min_##name(const llrb_set_##name* s)                                                \
    {                                                                                               \
        if(!s || s->size == 0) {                                                                    \
            return NULL;                                                                            \
        } else {                                                                                    \
            return &llrb_set_get_min_##name(s->root)->data;                                         \
        }                                                                                           \
    }                                                                                               \
                                                                                                    \
    T* llrb_set_max_##name(const llrb_set_##name* s)                                                \
    {                                                                                               \
        if(!s || s->size == 0) {                                                                    \
            return NULL;                                                                            \
        } else {                                                                                    \
            return &llrb_set_get_max_##name(s->root)->data;                                         \
        }                                                                                           \
    }                                                                                               \
                                                                                                    \
    int llrb_set_contains_##name(const llrb_set_##name* s, const T data)                            \
    {                                                                                               \
        return s && llrb_set_find_node_##name(s->root, data, s->compare) != NULL;                   \
    }                                                                                               \
                                                                                                    \
    int llrb_set_size_##name(const llrb_set_##name* s)                                              \
    {                                                                                               \
        return s ? s->size : 0;                                                                     \
    }                                                                                               \
                                                                                                    \
    int llrb_set_empty_##name(const llrb_set_##name* s)                                             \
    {                                                                                               \
        return s && (s->size == 0);                                                                 \
    }                                                                                               \
                                                                                                    \
    llrb_set_iter_##name* llrb_set_begin_##name(const llrb_set_##name* s)                           \
    {                                                                                               \
        if(!s) {                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        llrb_set_iter_##name* i = (llrb_set_iter_##name*) malloc(sizeof(llrb_set_iter_##name));     \
                                                                                                    \
        if(!i) {                                                                                    \
            perror("iter allocation failed");                                                       \
                                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        i->capacity = LLRB_INITIAL_CAPACITY;                                                        \
        i->stack = (llrb_set_node_##name**)                                                         \
                malloc(sizeof(llrb_set_node_##name*) * LLRB_INITIAL_CAPACITY);                      \
                                                                                                    \
        if(!i->stack) {                                                                             \
            perror("iter stack allocation failed");                                                 \
                                                                                                    \
            free(i);                                                                                \
                                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        i->current = 0;                                                                             \
        i->direction = LLRB_FORWARD;                                                                \
        i->compare = s->compare;                                                                    \
                                                                                                    \
        if(s->root) {                                                                               \
            llrb_set_insert_stack_##name(i, s->root, llrb_set_get_min_##name(s->root));             \
        }                                                                                           \
                                                                                                    \
        return i;                                                                                   \
    }                                                                                               \
                                                                                                    \
    llrb_set_iter_##name* llrb_set_rbegin_##name(const llrb_set_##name* s)                          \
    {                                                                                               \
        if(!s) {                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        llrb_set_iter_##name* i = (llrb_set_iter_##name*) malloc(sizeof(llrb_set_iter_##name));     \
                                                                                                    \
        if(!i) {                                                                                    \
            perror("iter allocation failed");                                                       \
                                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        i->capacity = LLRB_INITIAL_CAPACITY;                                                        \
        i->stack = (llrb_set_node_##name**)                                                         \
                malloc(sizeof(llrb_set_node_##name*) * LLRB_INITIAL_CAPACITY);                      \
                                                                                                    \
        if(!i->stack) {                                                                             \
            perror("iter stack allocation failed");                                                 \
                                                                                                    \
            free(i);                                                                                \
                                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        i->current = 0;                                                                             \
        i->direction = LLRB_REVERSE;                                                                \
        i->compare = s->compare;                                                                    \
                                                                                                    \
        if(s->root) {                                                                               \
            llrb_set_insert_stack_##name(i, s->root, llrb_set_get_max_##name(s->root));             \
        }                                                                                           \
                                                                                                    \
        return i;                                                                                   \
    }                                                                                               \
                                                                                                    \
    void llrb_set_free_iter_##name(llrb_set_iter_##name* i)                                         \
    {                                                                                               \
        if(!i) {                                                                                    \
            return;                                                                                 \
        }                                                                                           \
                                                                                                    \
        free(i->stack);                                                                             \
                                                                                                    \
        free(i);                                                                                    \
    }                                                                                               \
                                                                                                    \
    T* llrb_set_current_##name(llrb_set_iter_##name* i)                                             \
    {                                                                                               \
        if(!i) {                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        if(i->current == 0) {                                                                       \
            return LLRB_END_OF_ITER;                                                                \
        }                                                                                           \
                                                                                                    \
        return &i->stack[i->current]->data;                                                         \
    }                                                                                               \
                                                                                                    \
    int llrb_set_has_next_##name(llrb_set_iter_##name* i)                                           \
    {                                                                                               \
        return i && i->current != 0;                                                                \
    }                                                                                               \
                                                                                                    \
    T* llrb_set_next_##name(llrb_set_iter_##name* i)                                                \
    {                                                                                               \
        if(!i) {                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        if(i->current == 0) {                                                                       \
            return LLRB_END_OF_ITER;                                                                \
        }                                                                                           \
                                                                                                    \
        llrb_set_node_##name* current_node = i->stack[i->current--];                                \
                                                                                                    \
        if(i->direction == LLRB_FORWARD && current_node->right) {                                   \
            llrb_set_insert_stack_##name(i, current_node->right,                                    \
                    llrb_set_get_min_##name(current_node->right));                                  \
        } else if(i->direction == LLRB_REVERSE && current_node->left) {                             \
            llrb_set_insert_stack_##name(i, current_node->left,                                     \
                    llrb_set_get_max_##name(current_node->left));                                   \
        }                                                                                           \
                                                                                                    \
        return &current_node->data;                                                                 \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_get_node_##name(T data)                                   \
    {                                                                                               \
        llrb_set_node_##name* n = (llrb_set_node_##name*) calloc(sizeof(llrb_set_node_##name), 1);  \
                                                                                                    \
        if(!n) {                                                                                    \
            perror("node allocation failed");                                                       \
                                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        n->color = LLRB_RED;                                                                        \
        n->data = data;                                                                             \
                                                                                                    \
        return n;                                                                                   \
    }                                                                                               \
                                                                                                    \
    static void llrb_set_free_node_##name(llrb_set_node_##name* n, void (*free_data)(void*))        \
    {                                                                                               \
        if(n->left) {                                                                               \
            llrb_set_free_node_##name(n->left, free_data);                                          \
        }                                                                                           \
                                                                                                    \
        if(n->right) {                                                                              \
            llrb_set_free_node_##name(n->right, free_data);                                         \
        }                                                                                           \
                                                                                                    \
        if(free_data) {                                                                             \
            free_data(&n->data);                                                                    \
        }                                                                                           \
                                                                                                    \
        free(n);                                                                                    \
    }                                                                                               \
                                                                                                    \
    static int llrb_set_is_red_##name(const llrb_set_node_##name* n)                                \
    {                                                                                               \
        return n && n->color;                                                                       \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_rotate_left_##name(llrb_set_node_##name* n)               \
    {                                                                                               \
        if(!n->right) {                                                                             \
            return n;                                                                               \
        }                                                                                           \
                                                                                                    \
        llrb_set_node_##name* new_root = n->right;                                                  \
                                                                                                    \
        n->right = new_root->left;                                                                  \
        new_root->left = n;                                                                         \
                                                                                                    \
        return new_root;                                                                            \
    }                                                                                               \
                                                                                                    \
    static void llrb_set_change_color_##name(llrb_set_node_##name* first,                           \
            llrb_set_node_##name* second)                                                           \
    {                                                                                               \
        if(!first || !second) {                                                                     \
            return;                                                                                 \
        }                                                                                           \
                                                                                                    \
        int temp = first->color;                                                                    \
        first->color = second->color;                                                               \
        second->color = temp;                                                                       \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_lean_left_##name(llrb_set_node_##name* n)                 \
    {                                                                                               \
        llrb_set_change_color_##name(n, n->right);                                                  \
        return llrb_set_rotate_left_##name(n);                                                      \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_rotate_right_##name(llrb_set_node_##name* n)              \
    {                                                                                               \
        if(!n->left) {                                                                              \
            return n;                                                                               \
        }                                                                                           \
                                                                                                    \
        llrb_set_node_##name* new_root = n->left;                                                   \
                                                                                                    \
        n->left = new_root->right;                                                                  \
        new_root->right = n;                                                                        \
                                                                                                    \
        return new_root;                                                                            \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_lean_right_##name(llrb_set_node_##name* n)                \
    {                                                                                               \
        llrb_set_change_color_##name(n, n->left);                                                   \
        return llrb_set_rotate_right_##name(n);                                                     \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_flip_color_##name(llrb_set_node_##name* n)                \
    {                                                                                               \
        n->color = !n->color;                                                                       \
                                                                                                    \
        if(n->left) {                                                                               \
            n->left->color = !n->left->color;                                                       \
        }                                                                                           \
                                                                                                    \
        if(n->right) {                                                                              \
            n->right->color = !n->right->color;                                                     \
        }                                                                                           \
                                                                                                    \
        return n;                                                                                   \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_adjust_##name(llrb_set_node_##name* n)                    \
    {                                                                                               \
        if(llrb_set_is_red_##name(n->right)) {                                                      \
            if(llrb_set_is_red_##name(n->left)) {                                                   \
                return llrb_set_flip_color_##name(n);                                               \
            } else {                                                                                \
                return llrb_set_lean_left_##name(n);                                                \
            }                                                                                       \
        } else if(llrb_set_is_red_##name(n->left) && llrb_set_is_red_##name(n->left->left)) {       \
            return llrb_set_flip_color_##name(llrb_set_lean_right_##name(n));                       \
        } else {                                                                                    \
            return n;                                                                               \
        }                                                                                           \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_insert_node_##name(llrb_set_node_##name* n,               \
            llrb_set_node_##name* new_node, int (*compare)(const void*, const void*))               \
    {                                                                                               \
        if(!n) {                                                                                    \
            llrb_set_insert_flag_##name = 1;                                                        \
                                                                                                    \
            return new_node;                                                                        \
        }                                                                                           \
                                                                                                    \
        if(compare ? compare(&n->data, &new_node->data) : n->data < new_node->data) {               \
            n->right = llrb_set_insert_node_##name(n->right, new_node, compare);                    \
        } else if(compare ? compare(&new_node->data, &n->data) : new_node->data < n->data) {        \
            n->left = llrb_set_insert_node_##name(n->left, new_node, compare);                      \
        } else {                                                                                    \
            n->data = new_node->data;                                                               \
        }                                                                                           \
                                                                                                    \
        return llrb_set_adjust_##name(n);                                                           \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_move_red_left_##name(llrb_set_node_##name* n)             \
    {                                                                                               \
        n->color = LLRB_BLACK;                                                                      \
        n->left->color = LLRB_RED;                                                                  \
                                                                                                    \
        if(llrb_set_is_red_##name(n->right->left)) {                                                \
            n->right = llrb_set_rotate_right_##name(n->right);                                      \
            n = llrb_set_rotate_left_##name(n);                                                     \
        } else {                                                                                    \
            n->right->color = LLRB_RED;                                                             \
        }                                                                                           \
                                                                                                    \
        return n;                                                                                   \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_move_red_right_##name(llrb_set_node_##name* n)            \
    {                                                                                               \
        n->color = LLRB_BLACK;                                                                      \
        n->right->color = LLRB_RED;                                                                 \
                                                                                                    \
        if(llrb_set_is_red_##name(n->left->left)) {                                                 \
            n = llrb_set_rotate_right_##name(n);                                                    \
            n->color = LLRB_RED;                                                                    \
            n->left->color = LLRB_BLACK;                                                            \
        } else {                                                                                    \
            n->left->color = LLRB_RED;                                                              \
        }                                                                                           \
                                                                                                    \
        return n;                                                                                   \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_find_node_##name(llrb_set_node_##name* n, const T target, \
            int (*compare)(const void*, const void*))                                               \
    {                                                                                               \
        if(!n) {                                                                                    \
            return n;                                                                               \
        }                                                                                           \
                                                                                                    \
        if(compare ? compare(&n->data, &target) : n->data < target) {                               \
            return llrb_set_find_node_##name(n->right, target, compare);                            \
        } else if(compare ? compare(&target, &n->data) : target < n->data) {                        \
            return llrb_set_find_node_##name(n->left, target, compare);                             \
        } else {                                                                                    \
            return n;                                                                               \
        }                                                                                           \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_get_min_##name(llrb_set_node_##name* n)                   \
    {                                                                                               \
        if(!n->left) {                                                                              \
            return n;                                                                               \
        } else {                                                                                    \
            return llrb_set_get_min_##name(n->left);                                                \
        }                                                                                           \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_erase_min_##name(llrb_set_node_##name* n,                 \
            void (*free_data)(void*))                                                               \
    {                                                                                               \
        if(!n->left) {                                                                              \
            llrb_set_erase_flag_##name = 1;                                                         \
                                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        /* If there are no red nodes on the way down, move a red node to the left */                \
        if(!llrb_set_is_red_##name(n->left) && !llrb_set_is_red_##name(n->left->left)) {            \
            n = llrb_set_move_red_left_##name(n);                                                   \
        }                                                                                           \
                                                                                                    \
        llrb_set_node_##name* temp = llrb_set_erase_min_##name(n->left, free_data);                 \
                                                                                                    \
        if(!temp) {                                                                                 \
            llrb_set_free_node_##name(n->left, free_data);                                          \
            n->left = NULL;                                                                         \
        }                                                                                           \
                                                                                                    \
        return llrb_set_adjust_##name(n);                                                           \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_erase_node_##name(llrb_set_node_##name* n,                \
            const T target, int (*compare)(const void*, const void*),                               \
            void (*free_data)(void*))                                                               \
    {                                                                                               \
        if(compare ? compare(&target, &n->data) : target < n->data) {                               \
            if(!n->left) {                                                                          \
                return n;                                                                           \
            }                                                                                       \
                                                                                                    \
            if(!llrb_set_is_red_##name(n->left) && !llrb_set_is_red_##name(n->left->left)) {        \
                n = llrb_set_move_red_left_##name(n);                                               \
            }                                                                                       \
                                                                                                    \
            llrb_set_node_##name* temp =                                                            \
                    llrb_set_erase_node_##name(n->left, target, compare, free_data);                \
                                                                                                    \
            if(!temp && compare ? compare(&n->left->data, &target) : n->left->data < target == 0) { \
                llrb_set_free_node_##name(n->left, free_data);                                      \
                n->left = NULL;                                                                     \
            }                                                                                       \
        } else {                                                                                    \
            /* If there is a red node on the left while going down, move it to the right */         \
            if(llrb_set_is_red_##name(n->left)) {                                                   \
                n = llrb_set_lean_right_##name(n);                                                  \
            }                                                                                       \
                                                                                                    \
            if(!n->right) {                                                                         \
                /* If the target is a leaf node,                                                    \
                                                                                                    \
                   For your information, the case where a red node is on the left                   \
                   was handled above.                                                               \
                   There is no case where only a black node is on the left */                       \
                if(!(compare ? compare(&n->data, &target) : n->data < target)) {                    \
                    llrb_set_erase_flag_##name = 1;                                                 \
                                                                                                    \
                    return NULL;                                                                    \
                } else {                                                                            \
                    return n;                                                                       \
                }                                                                                   \
            }                                                                                       \
                                                                                                    \
            /* If there are no red nodes on the way down, move a red node to the left */            \
            if(!llrb_set_is_red_##name(n->right) && !llrb_set_is_red_##name(n->right->left)) {      \
                n = llrb_set_move_red_right_##name(n);                                              \
            }                                                                                       \
                                                                                                    \
            /* If the target is not a leaf node, */                                                 \
            if(!(compare ? compare(&n->data, &target) : n->data < target)) {                        \
                llrb_set_node_##name* successor = llrb_set_get_min_##name(n->right);                \
                n->data = successor->data;                                                          \
                                                                                                    \
                llrb_set_node_##name* temp = llrb_set_erase_min_##name(n->right, free_data);        \
                                                                                                    \
                if(!temp) {                                                                         \
                    llrb_set_free_node_##name(n->right, free_data);                                 \
                    n->right = NULL;                                                                \
                }                                                                                   \
            } else {                                                                                \
                llrb_set_node_##name* temp =                                                        \
                        llrb_set_erase_node_##name(n->right, target, compare, free_data);           \
                                                                                                    \
                if(!temp                                                                            \
                        && !(compare ? compare(&n->right->data, &target)                            \
                                : n->right->data < target)                                          \
                        && !(compare ? compare(&target, &n->right->data)                            \
                                : target < n->right->data)) {                                       \
                    llrb_set_free_node_##name(n->right, free_data);                                 \
                    n->right = NULL;                                                                \
                }                                                                                   \
            }                                                                                       \
        }                                                                                           \
                                                                                                    \
        return llrb_set_adjust_##name(n);                                                           \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_get_max_##name(llrb_set_node_##name* n)                   \
    {                                                                                               \
        if(!n->right) {                                                                             \
            return n;                                                                               \
        } else {                                                                                    \
            return llrb_set_get_max_##name(n->right);                                               \
        }                                                                                           \
    }                                                                                               \
                                                                                                    \
    static void llrb_set_resize_stack_##name(llrb_set_iter_##name* i)                               \
    {                                                                                               \
        if(i->current == i->capacity) {                                                             \
            i->capacity *= 2;                                                                       \
                                                                                                    \
            llrb_set_node_##name** resized_stack = (llrb_set_node_##name**)                         \
                    realloc(i->stack, sizeof(llrb_set_node_##name*) * i->capacity);                 \
                                                                                                    \
            if(!resized_stack) {                                                                    \
                perror("iter stack reallocation failed");                                           \
                                                                                                    \
                i->capacity /= 2;                                                                   \
                                                                                                    \
                return;                                                                             \
            }                                                                                       \
                                                                                                    \
            i->stack = resized_stack;                                                               \
        } else if(i->capacity > LLRB_INITIAL_CAPACITY && i->current < i->capacity / 4) {            \
            i->capacity /= 2;                                                                       \
                                                                                                    \
            llrb_set_node_##name** resized_stack = (llrb_set_node_##name**)                         \
                    realloc(i->stack, sizeof(llrb_set_node_##name*) * i->capacity);                 \
                                                                                                    \
            if(!resized_stack) {                                                                    \
                perror("iter stack reallocation failed");                                           \
                                                                                                    \
                i->capacity *= 2;                                                                   \
                                                                                                    \
                return;                                                                             \
            }                                                                                       \
                                                                                                    \
            i->stack = resized_stack;                                                               \
        }                                                                                           \
    }                                                                                               \
                                                                                                    \
    static void llrb_set_insert_stack_##name(llrb_set_iter_##name* i, llrb_set_node_##name* root,   \
            llrb_set_node_##name* n)                                                                \
    {                                                                                               \
        i->stack[++i->current] = root;                                                              \
                                                                                                    \
        for(; ; ) {                                                                                 \
        llrb_set_resize_stack_##name(i);                                                            \
                                                                                                    \
            if(i->compare ? i->compare(&i->stack[i->current]->data, &n->data)                       \
                    : i->stack[i->current]->data < n->data) {                                       \
                i->stack[++i->current] = i->stack[i->current]->right;                               \
            } else if(i->compare ? i->compare(&n->data, &i->stack[i->current]->data)                \
                    : n->data < i->stack[i->current]->data) {                                       \
                i->stack[++i->current] = i->stack[i->current]->left;                                \
            } else {                                                                                \
                break;                                                                              \
            }                                                                                       \
        }                                                                                           \
    }

LLRB_SET_DECLARE(i, int)
LLRB_SET_DECLARE(u, unsigned int)
LLRB_SET_DECLARE(ll, long long int)
LLRB_SET_DECLARE(f, float)
LLRB_SET_DECLARE(d, double)
LLRB_SET_DECLARE(c, char)
LLRB_SET_DECLARE(s, char*)
LLRB_SET_DECLARE(v, void*)
#endif

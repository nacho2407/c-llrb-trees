#ifndef LLRB_SET_H
#define LLRB_SET_H

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif
#define LLRB_SET_VERSION "0.0.1"

#ifndef LLRB_TREE
#define LLRB_TREE

/* llrb_set_node color */
#define LLRB_RED 1
#define LLRB_BLACK 0

// 반복자 스택의 크기. size_t가 64비트 이하인 시스템 가정
#define LLRB_ITER_STACK_SIZE 128

#if SIZE_MAX > 0xFFFFFFFFFFFFFFFF
#error "LLRB_ITER_STACK_SIZE assumes that size_t is at most 64 bits wide"
#endif

/* llrb_set_iter direction */
#define LLRB_FORWARD 1
#define LLRB_REVERSE 0

#define LLRB_ENOMEM (-1) // 메모리 할당 실패
#define LLRB_EINVAL (-2) // 잘못된 인자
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
        size_t size;                                                                                \
                                                                                                    \
        int (*compare)(const void*, const void*);                                                   \
        void (*free_data)(void*);                                                                   \
    } llrb_set_##name;                                                                              \
                                                                                                    \
    /* set을 수정하면 erase에 넘긴 반복자를 뺀 모든 반복자 무효 */                                  \
    typedef struct llrb_set_iter_##name                                                             \
    {                                                                                               \
        llrb_set_node_##name* stack[LLRB_ITER_STACK_SIZE];                                          \
                                                                                                    \
        size_t depth;                                                                               \
                                                                                                    \
        int direction;                                                                              \
    } llrb_set_iter_##name;                                                                         \
                                                                                                    \
    int llrb_set_init_##name(llrb_set_##name* s, int (*compare)(const void*, const void*),          \
            void (*free_data)(void*));                                                              \
    void llrb_set_destroy_##name(llrb_set_##name* s);                                               \
    int llrb_set_insert_##name(llrb_set_##name* s, T data);                                         \
    int llrb_set_remove_##name(llrb_set_##name* s, const T data);                                   \
    int llrb_set_erase_##name(llrb_set_##name* s, llrb_set_iter_##name* i);                         \
    void llrb_set_clear_##name(llrb_set_##name* s);                                                 \
    T const* llrb_set_find_##name(const llrb_set_##name* s, const T data, llrb_set_iter_##name* i); \
    T const* llrb_set_min_##name(const llrb_set_##name* s);                                         \
    T const* llrb_set_max_##name(const llrb_set_##name* s);                                         \
    int llrb_set_contains_##name(const llrb_set_##name* s, const T data);                           \
    size_t llrb_set_size_##name(const llrb_set_##name* s);                                          \
    int llrb_set_empty_##name(const llrb_set_##name* s);                                            \
    T const* llrb_set_begin_##name(const llrb_set_##name* s, llrb_set_iter_##name* i);              \
    T const* llrb_set_rbegin_##name(const llrb_set_##name* s, llrb_set_iter_##name* i);             \
    T const* llrb_set_current_##name(const llrb_set_iter_##name* i);                                \
    T const* llrb_set_next_##name(llrb_set_iter_##name* i);

// 반복자 i로 s의 모든 원소를 순서대로 방문
#define llrb_set_foreach(name, s, i, p)                                                             \
    for((p) = llrb_set_begin_##name((s), (i)); (p); (p) = llrb_set_next_##name(i))

// 역순 방문
#define llrb_set_foreach_reverse(name, s, i, p)                                                     \
    for((p) = llrb_set_rbegin_##name((s), (i)); (p); (p) = llrb_set_next_##name(i))

#define LLRB_SET_DEFINE(name, T, default_compare)                                                   \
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
            T data, int (*compare)(const void*, const void*), int* result);                         \
    static llrb_set_node_##name* llrb_set_move_red_left_##name(llrb_set_node_##name* n);            \
    static llrb_set_node_##name* llrb_set_move_red_right_##name(llrb_set_node_##name* n);           \
    static llrb_set_node_##name* llrb_set_get_min_##name(llrb_set_node_##name* n);                  \
    static llrb_set_node_##name* llrb_set_erase_min_##name(llrb_set_node_##name* n,                 \
            llrb_set_node_##name** detached);                                                       \
    static llrb_set_node_##name* llrb_set_erase_node_##name(llrb_set_node_##name* n,                \
            const T target, int (*compare)(const void*, const void*),                               \
            void (*free_data)(void*), int* erased);                                                 \
    static llrb_set_node_##name* llrb_set_get_max_##name(llrb_set_node_##name* n);                  \
    static void llrb_set_push_left_##name(llrb_set_iter_##name* i, llrb_set_node_##name* n);        \
    static void llrb_set_push_right_##name(llrb_set_iter_##name* i, llrb_set_node_##name* n);       \
    static T const* llrb_set_seek_##name(const llrb_set_##name* s, const T data, int direction,     \
            llrb_set_iter_##name* i);                                                               \
    static T const* llrb_set_peek_##name(const llrb_set_iter_##name* i);                            \
                                                                                                    \
    int llrb_set_init_##name(llrb_set_##name* s, int (*compare)(const void*, const void*),          \
            void (*free_data)(void*))                                                               \
    {                                                                                               \
        int (*fallback)(const void*, const void*) = (default_compare);                              \
                                                                                                    \
        if(!s || (!compare && !fallback)) {                                                         \
            return LLRB_EINVAL;                                                                     \
        }                                                                                           \
                                                                                                    \
        s->root = NULL;                                                                             \
        s->size = 0;                                                                                \
        s->compare = compare ? compare : fallback;                                                  \
        s->free_data = free_data;                                                                   \
                                                                                                    \
        return 0;                                                                                   \
    }                                                                                               \
                                                                                                    \
    void llrb_set_destroy_##name(llrb_set_##name* s)                                                \
    {                                                                                               \
        llrb_set_clear_##name(s);                                                                   \
    }                                                                                               \
                                                                                                    \
    int llrb_set_insert_##name(llrb_set_##name* s, T data)                                          \
    {                                                                                               \
        if(!s) {                                                                                    \
            return LLRB_EINVAL;                                                                     \
        }                                                                                           \
                                                                                                    \
        int result = 0;                                                                             \
                                                                                                    \
        s->root = llrb_set_insert_node_##name(s->root, data, s->compare, &result);                  \
                                                                                                    \
        if(s->root) {                                                                               \
            s->root->color = LLRB_BLACK;                                                            \
        }                                                                                           \
                                                                                                    \
        if(result == 1) {                                                                           \
            s->size++;                                                                              \
        }                                                                                           \
                                                                                                    \
        return result;                                                                              \
    }                                                                                               \
                                                                                                    \
    int llrb_set_remove_##name(llrb_set_##name* s, const T data)                                    \
    {                                                                                               \
        if(!s) {                                                                                    \
            return LLRB_EINVAL;                                                                     \
        }                                                                                           \
                                                                                                    \
        if(!s->root) {                                                                              \
            return 0;                                                                               \
        }                                                                                           \
                                                                                                    \
        int erased = 0;                                                                             \
                                                                                                    \
        s->root = llrb_set_erase_node_##name(s->root, data, s->compare, s->free_data, &erased);     \
                                                                                                    \
        if(s->root) {                                                                               \
            s->root->color = LLRB_BLACK;                                                            \
        }                                                                                           \
                                                                                                    \
        if(erased) {                                                                                \
            s->size--;                                                                              \
        }                                                                                           \
                                                                                                    \
        return erased;                                                                              \
    }                                                                                               \
                                                                                                    \
    int llrb_set_erase_##name(llrb_set_##name* s, llrb_set_iter_##name* i)                          \
    {                                                                                               \
        if(!s || !i) {                                                                              \
            return LLRB_EINVAL;                                                                     \
        }                                                                                           \
                                                                                                    \
        T const* current = llrb_set_current_##name(i);                                              \
                                                                                                    \
        if(!current) {                                                                              \
            return 0;                                                                               \
        }                                                                                           \
                                                                                                    \
        T target = *current;                                                                        \
                                                                                                    \
        T const* following = llrb_set_peek_##name(i);                                               \
                                                                                                    \
        if(!following) {                                                                            \
            i->depth = 0;                                                                           \
                                                                                                    \
            return llrb_set_remove_##name(s, target);                                               \
        }                                                                                           \
                                                                                                    \
        T next_data = *following;                                                                   \
        int erased = llrb_set_remove_##name(s, target);                                             \
                                                                                                    \
        llrb_set_seek_##name(s, next_data, i->direction, i);                                        \
                                                                                                    \
        return erased;                                                                              \
    }                                                                                               \
                                                                                                    \
    void llrb_set_clear_##name(llrb_set_##name* s)                                                  \
    {                                                                                               \
        if(!s) {                                                                                    \
            return;                                                                                 \
        }                                                                                           \
                                                                                                    \
        if(s->root) {                                                                               \
            llrb_set_free_node_##name(s->root, s->free_data);                                       \
        }                                                                                           \
                                                                                                    \
        s->root = NULL;                                                                             \
        s->size = 0;                                                                                \
    }                                                                                               \
                                                                                                    \
    T const* llrb_set_find_##name(const llrb_set_##name* s, const T data, llrb_set_iter_##name* i)  \
    {                                                                                               \
        return llrb_set_seek_##name(s, data, LLRB_FORWARD, i);                                      \
    }                                                                                               \
                                                                                                    \
    T const* llrb_set_min_##name(const llrb_set_##name* s)                                          \
    {                                                                                               \
        if(!s || s->size == 0) {                                                                    \
            return NULL;                                                                            \
        } else {                                                                                    \
            return &llrb_set_get_min_##name(s->root)->data;                                         \
        }                                                                                           \
    }                                                                                               \
                                                                                                    \
    T const* llrb_set_max_##name(const llrb_set_##name* s)                                          \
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
        return llrb_set_seek_##name(s, data, LLRB_FORWARD, NULL) != NULL;                           \
    }                                                                                               \
                                                                                                    \
    size_t llrb_set_size_##name(const llrb_set_##name* s)                                           \
    {                                                                                               \
        return s ? s->size : 0;                                                                     \
    }                                                                                               \
                                                                                                    \
    int llrb_set_empty_##name(const llrb_set_##name* s)                                             \
    {                                                                                               \
        return s && (s->size == 0);                                                                 \
    }                                                                                               \
                                                                                                    \
    T const* llrb_set_begin_##name(const llrb_set_##name* s, llrb_set_iter_##name* i)               \
    {                                                                                               \
        if(!i) {                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        i->depth = 0;                                                                               \
        i->direction = LLRB_FORWARD;                                                                \
                                                                                                    \
        if(s) {                                                                                     \
            llrb_set_push_left_##name(i, s->root);                                                  \
        }                                                                                           \
                                                                                                    \
        return llrb_set_current_##name(i);                                                          \
    }                                                                                               \
                                                                                                    \
    T const* llrb_set_rbegin_##name(const llrb_set_##name* s, llrb_set_iter_##name* i)              \
    {                                                                                               \
        if(!i) {                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        i->depth = 0;                                                                               \
        i->direction = LLRB_REVERSE;                                                                \
                                                                                                    \
        if(s) {                                                                                     \
            llrb_set_push_right_##name(i, s->root);                                                 \
        }                                                                                           \
                                                                                                    \
        return llrb_set_current_##name(i);                                                          \
    }                                                                                               \
                                                                                                    \
    T const* llrb_set_current_##name(const llrb_set_iter_##name* i)                                 \
    {                                                                                               \
        if(!i || i->depth == 0) {                                                                   \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        return &i->stack[i->depth - 1]->data;                                                       \
    }                                                                                               \
                                                                                                    \
    T const* llrb_set_next_##name(llrb_set_iter_##name* i)                                          \
    {                                                                                               \
        if(!i || i->depth == 0) {                                                                   \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        llrb_set_node_##name* n = i->stack[--i->depth];                                             \
                                                                                                    \
        if(i->direction == LLRB_FORWARD) {                                                          \
            llrb_set_push_left_##name(i, n->right);                                                 \
        } else {                                                                                    \
            llrb_set_push_right_##name(i, n->left);                                                 \
        }                                                                                           \
                                                                                                    \
        return llrb_set_current_##name(i);                                                          \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_get_node_##name(T data)                                   \
    {                                                                                               \
        llrb_set_node_##name* n = (llrb_set_node_##name*) calloc(1, sizeof(llrb_set_node_##name));  \
                                                                                                    \
        if(!n) {                                                                                    \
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
            T data, int (*compare)(const void*, const void*), int* result)                          \
    {                                                                                               \
        if(!n) {                                                                                    \
            llrb_set_node_##name* new_node = llrb_set_get_node_##name(data);                        \
                                                                                                    \
            *result = new_node ? 1 : LLRB_ENOMEM;                                                   \
                                                                                                    \
            return new_node;                                                                        \
        }                                                                                           \
                                                                                                    \
        int order = compare(&data, &n->data);                                                       \
                                                                                                    \
        if(order < 0) {                                                                             \
            n->left = llrb_set_insert_node_##name(n->left, data, compare, result);                  \
        } else if(order > 0) {                                                                      \
            n->right = llrb_set_insert_node_##name(n->right, data, compare, result);                \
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
            llrb_set_node_##name** detached)                                                        \
    {                                                                                               \
        /* 가장 작은 노드는 해제하지 않고 떼어 내기만 함 */                                         \
        if(!n->left) {                                                                              \
            *detached = n;                                                                          \
                                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        /* If there are no red nodes on the way down, move a red node to the left */                \
        if(!llrb_set_is_red_##name(n->left) && !llrb_set_is_red_##name(n->left->left)) {            \
            n = llrb_set_move_red_left_##name(n);                                                   \
        }                                                                                           \
                                                                                                    \
        n->left = llrb_set_erase_min_##name(n->left, detached);                                     \
                                                                                                    \
        return llrb_set_adjust_##name(n);                                                           \
    }                                                                                               \
                                                                                                    \
    static llrb_set_node_##name* llrb_set_erase_node_##name(llrb_set_node_##name* n,                \
            const T target, int (*compare)(const void*, const void*),                               \
            void (*free_data)(void*), int* erased)                                                  \
    {                                                                                               \
        if(compare(&target, &n->data) < 0) {                                                        \
            if(!n->left) {                                                                          \
                return n;                                                                           \
            }                                                                                       \
                                                                                                    \
            /* If there are no red nodes on the way down, move a red node to the left */            \
            if(!llrb_set_is_red_##name(n->left) && !llrb_set_is_red_##name(n->left->left)) {        \
                n = llrb_set_move_red_left_##name(n);                                               \
            }                                                                                       \
                                                                                                    \
            n->left = llrb_set_erase_node_##name(n->left, target, compare, free_data, erased);      \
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
                if(compare(&target, &n->data) == 0) {                                               \
                    if(free_data) {                                                                 \
                        free_data(&n->data);                                                        \
                    }                                                                               \
                                                                                                    \
                    free(n);                                                                        \
                                                                                                    \
                    *erased = 1;                                                                    \
                                                                                                    \
                    return NULL;                                                                    \
                } else {                                                                            \
                    return n;                                                                       \
                }                                                                                   \
            }                                                                                       \
                                                                                                    \
            /* If there are no red nodes on the way down, move a red node to the right */           \
            if(!llrb_set_is_red_##name(n->right) && !llrb_set_is_red_##name(n->right->left)) {      \
                n = llrb_set_move_red_right_##name(n);                                              \
            }                                                                                       \
                                                                                                    \
            /* If the target is not a leaf node, */                                                 \
            if(compare(&target, &n->data) == 0) {                                                   \
                llrb_set_node_##name* successor;                                                    \
                                                                                                    \
                n->right = llrb_set_erase_min_##name(n->right, &successor);                         \
                                                                                                    \
                successor->left = n->left;                                                          \
                successor->right = n->right;                                                        \
                successor->color = n->color;                                                        \
                                                                                                    \
                if(free_data) {                                                                     \
                    free_data(&n->data);                                                            \
                }                                                                                   \
                                                                                                    \
                free(n);                                                                            \
                                                                                                    \
                *erased = 1;                                                                        \
                                                                                                    \
                n = successor;                                                                      \
            } else {                                                                                \
                n->right = llrb_set_erase_node_##name(n->right, target, compare, free_data,         \
                        erased);                                                                    \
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
    static void llrb_set_push_left_##name(llrb_set_iter_##name* i, llrb_set_node_##name* n)         \
    {                                                                                               \
        for(; n; n = n->left) {                                                                     \
            i->stack[i->depth++] = n;                                                               \
        }                                                                                           \
    }                                                                                               \
                                                                                                    \
    static void llrb_set_push_right_##name(llrb_set_iter_##name* i, llrb_set_node_##name* n)        \
    {                                                                                               \
        for(; n; n = n->right) {                                                                    \
            i->stack[i->depth++] = n;                                                               \
        }                                                                                           \
    }                                                                                               \
                                                                                                    \
    static T const* llrb_set_seek_##name(const llrb_set_##name* s, const T data, int direction,     \
            llrb_set_iter_##name* i)                                                                \
    {                                                                                               \
        llrb_set_node_##name* n = s ? s->root : NULL;                                               \
                                                                                                    \
        if(i) {                                                                                     \
            i->depth = 0;                                                                           \
            i->direction = direction;                                                               \
        }                                                                                           \
                                                                                                    \
        while(n) {                                                                                  \
            int order = s->compare(&data, &n->data);                                                \
                                                                                                    \
            if(order == 0) {                                                                        \
                if(i) {                                                                             \
                    i->stack[i->depth++] = n;                                                       \
                }                                                                                   \
                                                                                                    \
                return &n->data;                                                                    \
            }                                                                                       \
                                                                                                    \
            /* 진행 방향으로 대상 다음에 오는 조상만 보관 */                                        \
            if(i && (order < 0) == (direction == LLRB_FORWARD)) {                                   \
                i->stack[i->depth++] = n;                                                           \
            }                                                                                       \
                                                                                                    \
            n = order < 0 ? n->left : n->right;                                                     \
        }                                                                                           \
                                                                                                    \
        if(i) {                                                                                     \
            i->depth = 0;                                                                           \
        }                                                                                           \
                                                                                                    \
        return NULL;                                                                                \
    }                                                                                               \
                                                                                                    \
    static T const* llrb_set_peek_##name(const llrb_set_iter_##name* i)                             \
    {                                                                                               \
        llrb_set_node_##name* n = i->stack[i->depth - 1];                                           \
                                                                                                    \
        if(i->direction == LLRB_FORWARD) {                                                          \
            if(n->right) {                                                                          \
                return &llrb_set_get_min_##name(n->right)->data;                                    \
            }                                                                                       \
        } else if(n->left) {                                                                        \
            return &llrb_set_get_max_##name(n->left)->data;                                         \
        }                                                                                           \
                                                                                                    \
        return i->depth > 1 ? &i->stack[i->depth - 2]->data : NULL;                                 \
    }

LLRB_SET_DECLARE(i, int)
LLRB_SET_DECLARE(u, unsigned int)
LLRB_SET_DECLARE(ll, long long int)
LLRB_SET_DECLARE(f, float)
LLRB_SET_DECLARE(d, double)
LLRB_SET_DECLARE(c, char)
LLRB_SET_DECLARE(s, char*)
LLRB_SET_DECLARE(v, void*)
#ifdef __cplusplus
}
#endif
#endif

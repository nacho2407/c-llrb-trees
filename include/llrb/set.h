#ifndef LLRB_SET_H
#define LLRB_SET_H

#include <stddef.h>
#include <stdlib.h>

#include "llrb/tree.h"

#ifdef __cplusplus
extern "C" {
#endif

// will be documented
#define LLRB_SET_DECLARE(name, T)                                                                   \
    /* 공통 코드의 타입과 포인터를 서로 변환할 수 있도록 base는 맨 앞에 */                          \
    typedef struct llrb_set_node_##name                                                             \
    {                                                                                               \
        llrb_node base;                                                                             \
                                                                                                    \
        T data;                                                                                     \
    } llrb_set_node_##name;                                                                         \
                                                                                                    \
    typedef struct llrb_set_##name                                                                  \
    {                                                                                               \
        llrb_tree base;                                                                             \
                                                                                                    \
        void (*free_data)(void*);                                                                   \
    } llrb_set_##name;                                                                              \
                                                                                                    \
    /* set을 수정하면 erase에 넘긴 반복자를 뺀 모든 반복자 무효 */                                  \
    typedef struct llrb_set_iter_##name                                                             \
    {                                                                                               \
        llrb_iter base;                                                                             \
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
    static T const* llrb_set_data_##name(const llrb_node* n);                                       \
    static llrb_node* llrb_set_create_##name(const void* data);                                     \
    static void llrb_set_release_##name(const llrb_set_##name* s, llrb_node* n);                    \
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
        llrb_tree_init(&s->base, compare ? compare : fallback,                                      \
                offsetof(llrb_set_node_##name, data));                                              \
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
        return llrb_tree_insert(&s->base, &data, llrb_set_create_##name);                           \
    }                                                                                               \
                                                                                                    \
    int llrb_set_remove_##name(llrb_set_##name* s, const T data)                                    \
    {                                                                                               \
        if(!s) {                                                                                    \
            return LLRB_EINVAL;                                                                     \
        }                                                                                           \
                                                                                                    \
        llrb_node* removed = llrb_tree_remove(&s->base, &data);                                     \
                                                                                                    \
        if(!removed) {                                                                              \
            return 0;                                                                               \
        }                                                                                           \
                                                                                                    \
        llrb_set_release_##name(s, removed);                                                        \
                                                                                                    \
        return 1;                                                                                   \
    }                                                                                               \
                                                                                                    \
    int llrb_set_erase_##name(llrb_set_##name* s, llrb_set_iter_##name* i)                          \
    {                                                                                               \
        if(!s || !i) {                                                                              \
            return LLRB_EINVAL;                                                                     \
        }                                                                                           \
                                                                                                    \
        llrb_node* removed = llrb_tree_erase(&s->base, &i->base);                                   \
                                                                                                    \
        if(!removed) {                                                                              \
            return 0;                                                                               \
        }                                                                                           \
                                                                                                    \
        llrb_set_release_##name(s, removed);                                                        \
                                                                                                    \
        return 1;                                                                                   \
    }                                                                                               \
                                                                                                    \
    void llrb_set_clear_##name(llrb_set_##name* s)                                                  \
    {                                                                                               \
        if(!s) {                                                                                    \
            return;                                                                                 \
        }                                                                                           \
                                                                                                    \
        for(llrb_node* n = llrb_tree_detach(&s->base); n; n = llrb_tree_detach(&s->base)) {         \
            llrb_set_release_##name(s, n);                                                          \
        }                                                                                           \
    }                                                                                               \
                                                                                                    \
    T const* llrb_set_find_##name(const llrb_set_##name* s, const T data, llrb_set_iter_##name* i)  \
    {                                                                                               \
        return llrb_set_data_##name(llrb_tree_find((const llrb_tree*) s, &data, (llrb_iter*) i));   \
    }                                                                                               \
                                                                                                    \
    T const* llrb_set_min_##name(const llrb_set_##name* s)                                          \
    {                                                                                               \
        return llrb_set_data_##name(llrb_tree_min((const llrb_tree*) s));                           \
    }                                                                                               \
                                                                                                    \
    T const* llrb_set_max_##name(const llrb_set_##name* s)                                          \
    {                                                                                               \
        return llrb_set_data_##name(llrb_tree_max((const llrb_tree*) s));                           \
    }                                                                                               \
                                                                                                    \
    int llrb_set_contains_##name(const llrb_set_##name* s, const T data)                            \
    {                                                                                               \
        return llrb_tree_find((const llrb_tree*) s, &data, NULL) != NULL;                           \
    }                                                                                               \
                                                                                                    \
    size_t llrb_set_size_##name(const llrb_set_##name* s)                                           \
    {                                                                                               \
        return s ? s->base.size : 0;                                                                \
    }                                                                                               \
                                                                                                    \
    int llrb_set_empty_##name(const llrb_set_##name* s)                                             \
    {                                                                                               \
        return s && (s->base.size == 0);                                                            \
    }                                                                                               \
                                                                                                    \
    T const* llrb_set_begin_##name(const llrb_set_##name* s, llrb_set_iter_##name* i)               \
    {                                                                                               \
        return llrb_set_data_##name(llrb_tree_begin((const llrb_tree*) s, (llrb_iter*) i));         \
    }                                                                                               \
                                                                                                    \
    T const* llrb_set_rbegin_##name(const llrb_set_##name* s, llrb_set_iter_##name* i)              \
    {                                                                                               \
        return llrb_set_data_##name(llrb_tree_rbegin((const llrb_tree*) s, (llrb_iter*) i));        \
    }                                                                                               \
                                                                                                    \
    T const* llrb_set_current_##name(const llrb_set_iter_##name* i)                                 \
    {                                                                                               \
        return llrb_set_data_##name(llrb_tree_current((const llrb_iter*) i));                       \
    }                                                                                               \
                                                                                                    \
    T const* llrb_set_next_##name(llrb_set_iter_##name* i)                                          \
    {                                                                                               \
        return llrb_set_data_##name(llrb_tree_next((llrb_iter*) i));                                \
    }                                                                                               \
                                                                                                    \
    static T const* llrb_set_data_##name(const llrb_node* n)                                        \
    {                                                                                               \
        return n ? &((const llrb_set_node_##name*) n)->data : NULL;                                 \
    }                                                                                               \
                                                                                                    \
    static llrb_node* llrb_set_create_##name(const void* data)                                      \
    {                                                                                               \
        llrb_set_node_##name* n = (llrb_set_node_##name*) calloc(1, sizeof(llrb_set_node_##name));  \
                                                                                                    \
        if(!n) {                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        n->data = *(T const*) data;                                                                 \
                                                                                                    \
        return &n->base;                                                                            \
    }                                                                                               \
                                                                                                    \
    static void llrb_set_release_##name(const llrb_set_##name* s, llrb_node* n)                     \
    {                                                                                               \
        llrb_set_node_##name* node = (llrb_set_node_##name*) n;                                     \
                                                                                                    \
        if(s->free_data) {                                                                          \
            s->free_data(&node->data);                                                              \
        }                                                                                           \
                                                                                                    \
        free(node);                                                                                 \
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

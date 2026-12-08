#ifndef LLRB_MAP_H
#define LLRB_MAP_H

#include <stddef.h>
#include <stdlib.h>

#include "llrb/tree.h"

#ifdef __cplusplus
extern "C" {
#endif
#define LLRB_MAP_DECLARE(name, K, V)                                                                \
    typedef struct llrb_map_entry_##name                                                            \
    {                                                                                               \
        K key;                                                                                      \
        V value;                                                                                    \
    } llrb_map_entry_##name;                                                                        \
                                                                                                    \
    /* 공통 코드의 타입과 포인터를 서로 변환할 수 있도록 base는 맨 앞에 */                          \
    typedef struct llrb_map_node_##name                                                             \
    {                                                                                               \
        llrb_node base;                                                                             \
                                                                                                    \
        llrb_map_entry_##name data;                                                                 \
    } llrb_map_node_##name;                                                                         \
                                                                                                    \
    typedef struct llrb_map_##name                                                                  \
    {                                                                                               \
        llrb_tree base;                                                                             \
                                                                                                    \
        void (*free_key)(void*);                                                                    \
        void (*free_value)(void*);                                                                  \
    } llrb_map_##name;                                                                              \
                                                                                                    \
    /* map을 수정하면 erase에 넘긴 반복자를 뺀 모든 반복자 무효 */                                  \
    typedef struct llrb_map_iter_##name                                                             \
    {                                                                                               \
        llrb_iter base;                                                                             \
    } llrb_map_iter_##name;                                                                         \
                                                                                                    \
    int llrb_map_init_##name(llrb_map_##name* m, int (*compare)(const void*, const void*),          \
            void (*free_key)(void*), void (*free_value)(void*));                                    \
    void llrb_map_destroy_##name(llrb_map_##name* m);                                               \
    int llrb_map_insert_##name(llrb_map_##name* m, K key, V value);                                 \
    V* llrb_map_get_##name(const llrb_map_##name* m, const K key);                                  \
    int llrb_map_remove_##name(llrb_map_##name* m, const K key);                                    \
    int llrb_map_erase_##name(llrb_map_##name* m, llrb_map_iter_##name* i);                         \
    void llrb_map_clear_##name(llrb_map_##name* m);                                                 \
    llrb_map_entry_##name* llrb_map_find_##name(const llrb_map_##name* m, const K key,              \
            llrb_map_iter_##name* i);                                                               \
    llrb_map_entry_##name* llrb_map_min_##name(const llrb_map_##name* m);                           \
    llrb_map_entry_##name* llrb_map_max_##name(const llrb_map_##name* m);                           \
    int llrb_map_contains_##name(const llrb_map_##name* m, const K key);                            \
    size_t llrb_map_size_##name(const llrb_map_##name* m);                                          \
    int llrb_map_empty_##name(const llrb_map_##name* m);                                            \
    llrb_map_entry_##name* llrb_map_begin_##name(const llrb_map_##name* m,                          \
            llrb_map_iter_##name* i);                                                               \
    llrb_map_entry_##name* llrb_map_rbegin_##name(const llrb_map_##name* m,                         \
            llrb_map_iter_##name* i);                                                               \
    llrb_map_entry_##name* llrb_map_current_##name(const llrb_map_iter_##name* i);                  \
    llrb_map_entry_##name* llrb_map_next_##name(llrb_map_iter_##name* i);

// 반복자 i로 m의 모든 원소를 키 순서대로 방문
#define llrb_map_foreach(name, m, i, p)                                                             \
    for((p) = llrb_map_begin_##name((m), (i)); (p); (p) = llrb_map_next_##name(i))

// 역순 방문
#define llrb_map_foreach_reverse(name, m, i, p)                                                     \
    for((p) = llrb_map_rbegin_##name((m), (i)); (p); (p) = llrb_map_next_##name(i))

#define LLRB_MAP_DEFINE(name, K, V, default_compare)                                                \
    static llrb_map_entry_##name* llrb_map_data_##name(llrb_node* n);                               \
    static llrb_node* llrb_map_create_##name(const void* data);                                     \
    static void llrb_map_release_##name(const llrb_map_##name* m, llrb_node* n);                    \
                                                                                                    \
    int llrb_map_init_##name(llrb_map_##name* m, int (*compare)(const void*, const void*),          \
            void (*free_key)(void*), void (*free_value)(void*))                                     \
    {                                                                                               \
        int (*fallback)(const void*, const void*) = (default_compare);                              \
                                                                                                    \
        if(!m || (!compare && !fallback)) {                                                         \
            return LLRB_EINVAL;                                                                     \
        }                                                                                           \
                                                                                                    \
        llrb_tree_init(&m->base, compare ? compare : fallback,                                      \
                offsetof(llrb_map_node_##name, data));                                              \
        m->free_key = free_key;                                                                     \
        m->free_value = free_value;                                                                 \
                                                                                                    \
        return 0;                                                                                   \
    }                                                                                               \
                                                                                                    \
    void llrb_map_destroy_##name(llrb_map_##name* m)                                                \
    {                                                                                               \
        llrb_map_clear_##name(m);                                                                   \
    }                                                                                               \
                                                                                                    \
    int llrb_map_insert_##name(llrb_map_##name* m, K key, V value)                                  \
    {                                                                                               \
        if(!m) {                                                                                    \
            return LLRB_EINVAL;                                                                     \
        }                                                                                           \
                                                                                                    \
        llrb_map_entry_##name entry;                                                                \
                                                                                                    \
        entry.key = key;                                                                            \
        entry.value = value;                                                                        \
                                                                                                    \
        return llrb_tree_insert(&m->base, &entry, llrb_map_create_##name);                          \
    }                                                                                               \
                                                                                                    \
    V* llrb_map_get_##name(const llrb_map_##name* m, const K key)                                   \
    {                                                                                               \
        llrb_map_entry_##name* entry =                                                              \
                llrb_map_data_##name(llrb_tree_find((const llrb_tree*) m, &key, NULL));             \
                                                                                                    \
        return entry ? &entry->value : NULL;                                                        \
    }                                                                                               \
                                                                                                    \
    int llrb_map_remove_##name(llrb_map_##name* m, const K key)                                     \
    {                                                                                               \
        if(!m) {                                                                                    \
            return LLRB_EINVAL;                                                                     \
        }                                                                                           \
                                                                                                    \
        llrb_node* removed = llrb_tree_remove(&m->base, &key);                                      \
                                                                                                    \
        if(!removed) {                                                                              \
            return 0;                                                                               \
        }                                                                                           \
                                                                                                    \
        llrb_map_release_##name(m, removed);                                                        \
                                                                                                    \
        return 1;                                                                                   \
    }                                                                                               \
                                                                                                    \
    int llrb_map_erase_##name(llrb_map_##name* m, llrb_map_iter_##name* i)                          \
    {                                                                                               \
        if(!m || !i) {                                                                              \
            return LLRB_EINVAL;                                                                     \
        }                                                                                           \
                                                                                                    \
        llrb_node* removed = llrb_tree_erase(&m->base, &i->base);                                   \
                                                                                                    \
        if(!removed) {                                                                              \
            return 0;                                                                               \
        }                                                                                           \
                                                                                                    \
        llrb_map_release_##name(m, removed);                                                        \
                                                                                                    \
        return 1;                                                                                   \
    }                                                                                               \
                                                                                                    \
    void llrb_map_clear_##name(llrb_map_##name* m)                                                  \
    {                                                                                               \
        if(!m) {                                                                                    \
            return;                                                                                 \
        }                                                                                           \
                                                                                                    \
        for(llrb_node* n = llrb_tree_detach(&m->base); n; n = llrb_tree_detach(&m->base)) {         \
            llrb_map_release_##name(m, n);                                                          \
        }                                                                                           \
    }                                                                                               \
                                                                                                    \
    llrb_map_entry_##name* llrb_map_find_##name(const llrb_map_##name* m, const K key,              \
            llrb_map_iter_##name* i)                                                                \
    {                                                                                               \
        return llrb_map_data_##name(llrb_tree_find((const llrb_tree*) m, &key, (llrb_iter*) i));    \
    }                                                                                               \
                                                                                                    \
    llrb_map_entry_##name* llrb_map_min_##name(const llrb_map_##name* m)                            \
    {                                                                                               \
        return llrb_map_data_##name(llrb_tree_min((const llrb_tree*) m));                           \
    }                                                                                               \
                                                                                                    \
    llrb_map_entry_##name* llrb_map_max_##name(const llrb_map_##name* m)                            \
    {                                                                                               \
        return llrb_map_data_##name(llrb_tree_max((const llrb_tree*) m));                           \
    }                                                                                               \
                                                                                                    \
    int llrb_map_contains_##name(const llrb_map_##name* m, const K key)                             \
    {                                                                                               \
        return llrb_tree_find((const llrb_tree*) m, &key, NULL) != NULL;                            \
    }                                                                                               \
                                                                                                    \
    size_t llrb_map_size_##name(const llrb_map_##name* m)                                           \
    {                                                                                               \
        return m ? m->base.size : 0;                                                                \
    }                                                                                               \
                                                                                                    \
    int llrb_map_empty_##name(const llrb_map_##name* m)                                             \
    {                                                                                               \
        return m && (m->base.size == 0);                                                            \
    }                                                                                               \
                                                                                                    \
    llrb_map_entry_##name* llrb_map_begin_##name(const llrb_map_##name* m,                          \
            llrb_map_iter_##name* i)                                                                \
    {                                                                                               \
        return llrb_map_data_##name(llrb_tree_begin((const llrb_tree*) m, (llrb_iter*) i));         \
    }                                                                                               \
                                                                                                    \
    llrb_map_entry_##name* llrb_map_rbegin_##name(const llrb_map_##name* m,                         \
            llrb_map_iter_##name* i)                                                                \
    {                                                                                               \
        return llrb_map_data_##name(llrb_tree_rbegin((const llrb_tree*) m, (llrb_iter*) i));        \
    }                                                                                               \
                                                                                                    \
    llrb_map_entry_##name* llrb_map_current_##name(const llrb_map_iter_##name* i)                   \
    {                                                                                               \
        return llrb_map_data_##name(llrb_tree_current((const llrb_iter*) i));                       \
    }                                                                                               \
                                                                                                    \
    llrb_map_entry_##name* llrb_map_next_##name(llrb_map_iter_##name* i)                            \
    {                                                                                               \
        return llrb_map_data_##name(llrb_tree_next((llrb_iter*) i));                                \
    }                                                                                               \
                                                                                                    \
    static llrb_map_entry_##name* llrb_map_data_##name(llrb_node* n)                                \
    {                                                                                               \
        return n ? &((llrb_map_node_##name*) n)->data : NULL;                                       \
    }                                                                                               \
                                                                                                    \
    static llrb_node* llrb_map_create_##name(const void* data)                                      \
    {                                                                                               \
        llrb_map_node_##name* n = (llrb_map_node_##name*) calloc(1, sizeof(llrb_map_node_##name));  \
                                                                                                    \
        if(!n) {                                                                                    \
            return NULL;                                                                            \
        }                                                                                           \
                                                                                                    \
        n->data = *(const llrb_map_entry_##name*) data;                                             \
                                                                                                    \
        return &n->base;                                                                            \
    }                                                                                               \
                                                                                                    \
    static void llrb_map_release_##name(const llrb_map_##name* m, llrb_node* n)                     \
    {                                                                                               \
        llrb_map_node_##name* node = (llrb_map_node_##name*) n;                                     \
                                                                                                    \
        if(m->free_key) {                                                                           \
            m->free_key(&node->data.key);                                                           \
        }                                                                                           \
                                                                                                    \
        if(m->free_value) {                                                                         \
            m->free_value(&node->data.value);                                                       \
        }                                                                                           \
                                                                                                    \
        free(node);                                                                                 \
    }
#ifdef __cplusplus
}
#endif
#endif

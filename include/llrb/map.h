/*!
 * \file map.h
 *
 * \brief LLRB 트리 기반 map. 키와 값 타입마다 DECLARE와 DEFINE 매크로로 만듦
 *        LLRB tree based map.
 *        create one for each key and value type with the DECLARE and DEFINE macros
 */

#ifndef LLRB_MAP_H
#define LLRB_MAP_H

#include <stddef.h>
#include <stdlib.h>

#include "llrb/tree.h"

#ifdef __cplusplus
extern "C" {
#endif
/*!
 * \brief 키 타입이 K, 값 타입이 V인 map의 타입과 함수를 선언한다
 *        declares the types and functions of a map whose key type is K and value type is V
 *
 * \param name 타입과 함수 이름 끝에 붙일 이름
 *             the name appended to the type and function names
 * \param K 키 타입. 넣은 원소의 key는 바꾸지 않아야 함
 *          the key type. the key of an inserted element must not be changed
 * \param V 값 타입
 *          the value type
 */
#define LLRB_MAP_DECLARE(name, K, V)                                                                \
    /*!                                                                                             \
     * \brief 키와 값을 묶은 map의 원소                                                             \
     *        element of a map that pairs a key with a value                                        \
     */                                                                                             \
    typedef struct llrb_map_entry_##name                                                            \
    {                                                                                               \
        /* 넣은 뒤에는 바꾸지 않아야 함 */                                                          \
        /* must not be changed after insertion */                                                   \
        K key;                                                                                      \
                                                                                                    \
        V value;                                                                                    \
    } llrb_map_entry_##name;                                                                        \
                                                                                                    \
    /* 공통 코드의 타입과 포인터를 서로 변환할 수 있도록 base는 맨 앞에 */                          \
    /* base comes first so that types and pointers can be converted to and from the common code */  \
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
    /* modifying the map invalidates all iterators except the one passed to erase */                \
    typedef struct llrb_map_iter_##name                                                             \
    {                                                                                               \
        llrb_iter base;                                                                             \
    } llrb_map_iter_##name;                                                                         \
                                                                                                    \
    /*!                                                                                             \
     * \brief map을 빈 상태로 초기화한다                                                            \
     *        initializes an empty map                                                              \
     *                                                                                              \
     * \param m 초기화할 map                                                                        \
     *          the map to initialize                                                               \
     * \param compare 키 비교 함수. NULL이면 DEFINE에 준 기본 비교 함수 사용                        \
     *                the key compare function.                                                     \
     *                uses the default compare function given to DEFINE if NULL                     \
     * \param free_key 원소를 버릴 때 키의 주소로 부를 해제 함수. NULL이면 부르지 않음              \
     *                 the deallocation function called with the address of the key when an element \
     *                 is discarded. not called if NULL                                             \
     * \param free_value 원소를 버릴 때 값의 주소로 부를 해제 함수. NULL이면 부르지 않음            \
     *                   the deallocation function called with the address of the value when an     \
     *                   element is discarded. not called if NULL                                   \
     * \return 성공하면 0, m이 NULL이거나 쓸 비교 함수가 없으면 LLRB_EINVAL                         \
     *         0 on success, and LLRB_EINVAL if m is NULL or there is no compare function to use    \
     */                                                                                             \
    int llrb_map_init_##name(llrb_map_##name* m, int (*compare)(const void*, const void*),          \
            void (*free_key)(void*), void (*free_value)(void*));                                    \
                                                                                                    \
    /*!                                                                                             \
     * \brief 다 쓴 map의 모든 원소를 버린다                                                        \
     *        discards all elements of a map that is no longer used                                 \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     */                                                                                             \
    void llrb_map_destroy_##name(llrb_map_##name* m);                                               \
                                                                                                    \
    /*!                                                                                             \
     * \brief 키와 값을 넣는다                                                                      \
     *        inserts a key and a value                                                             \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     * \param key 넣을 키. 넣지 못한 키와 값의 해제는 호출한 쪽 몫                                  \
     *            the key to insert.                                                                \
     *            the caller is responsible for freeing a key and value that were not inserted      \
     * \param value 넣을 값. 키가 이미 있으면 덮어쓰지 않음                                         \
     *              the value to insert. not overwritten if the key already exists                  \
     * \return 넣었으면 1, 이미 있으면 0, 할당에 실패하면 LLRB_ENOMEM, m이 NULL이면 LLRB_EINVAL     \
     *         1 if inserted, 0 if already present, LLRB_ENOMEM if allocation fails,                \
     *         and LLRB_EINVAL if m is NULL                                                         \
     */                                                                                             \
    int llrb_map_insert_##name(llrb_map_##name* m, K key, V value);                                 \
                                                                                                    \
    /*!                                                                                             \
     * \brief 키에 해당하는 값을 구한다                                                             \
     *        gets the value for a key                                                              \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     * \param key 찾을 키                                                                           \
     *            the key to find                                                                   \
     * \return 값의 주소, 키가 없으면 NULL. 값은 이 주소로 바꿀 수 있음                             \
     *         the address of the value, or NULL if the key is not found.                           \
     *         the value can be changed through this address                                        \
     */                                                                                             \
    V* llrb_map_get_##name(const llrb_map_##name* m, const K key);                                  \
                                                                                                    \
    /*!                                                                                             \
     * \brief 키에 해당하는 원소를 지운다                                                           \
     *        removes the element for a key                                                         \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     * \param key 지울 키                                                                           \
     *            the key to remove                                                                 \
     * \return 지웠으면 1, 없으면 0, m이 NULL이면 LLRB_EINVAL                                       \
     *         1 if removed, 0 if not found, and LLRB_EINVAL if m is NULL                           \
     */                                                                                             \
    int llrb_map_remove_##name(llrb_map_##name* m, const K key);                                    \
                                                                                                    \
    /*!                                                                                             \
     * \brief 반복자가 가리키는 원소를 지우고 반복자를 다음 원소로 옮긴다                           \
     *        removes the element the iterator points to and moves the iterator to the next element \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     * \param i 지울 원소를 가리키는 반복자                                                         \
     *          the iterator pointing to the element to remove                                      \
     * \return 지웠으면 1, 반복자가 끝났으면 0, 인자가 NULL이면 LLRB_EINVAL                         \
     *         1 if removed, 0 if the iterator is at the end,                                       \
     *         and LLRB_EINVAL if an argument is NULL                                               \
     */                                                                                             \
    int llrb_map_erase_##name(llrb_map_##name* m, llrb_map_iter_##name* i);                         \
                                                                                                    \
    /*!                                                                                             \
     * \brief 모든 원소를 지운다                                                                    \
     *        removes all elements                                                                  \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     */                                                                                             \
    void llrb_map_clear_##name(llrb_map_##name* m);                                                 \
                                                                                                    \
    /*!                                                                                             \
     * \brief 키에 해당하는 원소를 찾는다                                                           \
     *        finds the element for a key                                                           \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     * \param key 찾을 키                                                                           \
     *            the key to find                                                                   \
     * \param i 찾은 원소부터 순회할 반복자. NULL이면 쓰지 않음                                     \
     *          the iterator to traverse from the found element. not used if NULL                   \
     * \return 찾은 원소의 주소, 없으면 NULL                                                        \
     *         the address of the found element, or NULL if not found                               \
     */                                                                                             \
    llrb_map_entry_##name* llrb_map_find_##name(const llrb_map_##name* m, const K key,              \
            llrb_map_iter_##name* i);                                                               \
                                                                                                    \
    /*!                                                                                             \
     * \brief 키가 가장 작은 원소를 구한다                                                          \
     *        gets the element with the smallest key                                                \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     * \return 키가 가장 작은 원소의 주소, 비어 있으면 NULL                                         \
     *         the address of the element with the smallest key, or NULL if empty                   \
     */                                                                                             \
    llrb_map_entry_##name* llrb_map_min_##name(const llrb_map_##name* m);                           \
                                                                                                    \
    /*!                                                                                             \
     * \brief 키가 가장 큰 원소를 구한다                                                            \
     *        gets the element with the largest key                                                 \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     * \return 키가 가장 큰 원소의 주소, 비어 있으면 NULL                                           \
     *         the address of the element with the largest key, or NULL if empty                    \
     */                                                                                             \
    llrb_map_entry_##name* llrb_map_max_##name(const llrb_map_##name* m);                           \
                                                                                                    \
    /*!                                                                                             \
     * \brief 키가 있는지 확인한다                                                                  \
     *        checks whether a key exists                                                           \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     * \param key 찾을 키                                                                           \
     *            the key to find                                                                   \
     * \return 있으면 1, 없으면 0                                                                   \
     *         1 if present, and 0 otherwise                                                        \
     */                                                                                             \
    int llrb_map_contains_##name(const llrb_map_##name* m, const K key);                            \
                                                                                                    \
    /*!                                                                                             \
     * \brief 원소 수를 구한다                                                                      \
     *        gets the number of elements                                                           \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     * \return 원소 수, m이 NULL이면 0                                                              \
     *         the number of elements, or 0 if m is NULL                                            \
     */                                                                                             \
    size_t llrb_map_size_##name(const llrb_map_##name* m);                                          \
                                                                                                    \
    /*!                                                                                             \
     * \brief map이 비어 있는지 확인한다                                                            \
     *        checks whether the map is empty                                                       \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     * \return 비어 있으면 1, 아니거나 m이 NULL이면 0                                               \
     *         1 if empty, and 0 if not empty or m is NULL                                          \
     */                                                                                             \
    int llrb_map_empty_##name(const llrb_map_##name* m);                                            \
                                                                                                    \
    /*!                                                                                             \
     * \brief 반복자를 첫 원소에 둔다                                                               \
     *        places the iterator at the first element                                              \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     * \param i 초기화할 반복자                                                                     \
     *          the iterator to initialize                                                          \
     * \return 첫 원소의 주소, 비어 있으면 NULL                                                     \
     *         the address of the first element, or NULL if empty                                   \
     */                                                                                             \
    llrb_map_entry_##name* llrb_map_begin_##name(const llrb_map_##name* m,                          \
            llrb_map_iter_##name* i);                                                               \
                                                                                                    \
    /*!                                                                                             \
     * \brief 반복자를 마지막 원소에 두고 역순으로 순회하게 한다                                    \
     *        places the iterator at the last element to traverse in reverse order                  \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     * \param i 초기화할 반복자                                                                     \
     *          the iterator to initialize                                                          \
     * \return 마지막 원소의 주소, 비어 있으면 NULL                                                 \
     *         the address of the last element, or NULL if empty                                    \
     */                                                                                             \
    llrb_map_entry_##name* llrb_map_rbegin_##name(const llrb_map_##name* m,                         \
            llrb_map_iter_##name* i);                                                               \
                                                                                                    \
    /*!                                                                                             \
     * \brief 반복자가 가리키는 원소를 구한다                                                       \
     *        gets the element the iterator points to                                               \
     *                                                                                              \
     * \param i 대상 반복자                                                                         \
     *          the target iterator                                                                 \
     * \return 현재 원소의 주소, 순회가 끝났으면 NULL                                               \
     *         the address of the current element, or NULL if the traversal is over                 \
     */                                                                                             \
    llrb_map_entry_##name* llrb_map_current_##name(const llrb_map_iter_##name* i);                  \
                                                                                                    \
    /*!                                                                                             \
     * \brief 반복자를 다음 원소로 옮긴다                                                           \
     *        moves the iterator to the next element                                                \
     *                                                                                              \
     * \param i 대상 반복자                                                                         \
     *          the target iterator                                                                 \
     * \return 옮긴 뒤의 원소의 주소, 순회가 끝나면 NULL                                            \
     *         the address of the element after the move, or NULL when the traversal ends           \
     */                                                                                             \
    llrb_map_entry_##name* llrb_map_next_##name(llrb_map_iter_##name* i);

/*!
 * \brief map의 모든 원소를 키 순서대로 방문한다
 *        visits all elements of the map in key order
 *
 * \param name DECLARE에 준 이름
 *             the name given to DECLARE
 * \param m 대상 map
 *          the target map
 * \param i 순회에 쓸 반복자의 주소(llrb_map_iter_##name*)
 *          the address of the iterator used for the traversal (llrb_map_iter_##name*)
 * \param p 원소의 주소를 받을 변수(llrb_map_entry_##name*)
 *          the variable that receives the address of each element (llrb_map_entry_##name*)
 */
#define llrb_map_foreach(name, m, i, p)                                                             \
    for((p) = llrb_map_begin_##name((m), (i)); (p); (p) = llrb_map_next_##name(i))

/*!
 * \brief map의 모든 원소를 키 역순으로 방문한다
 *        visits all elements of the map in reverse key order
 *
 * \param name DECLARE에 준 이름
 *             the name given to DECLARE
 * \param m 대상 map
 *          the target map
 * \param i 순회에 쓸 반복자의 주소(llrb_map_iter_##name*)
 *          the address of the iterator used for the traversal (llrb_map_iter_##name*)
 * \param p 원소의 주소를 받을 변수(llrb_map_entry_##name*)
 *          the variable that receives the address of each element (llrb_map_entry_##name*)
 */
#define llrb_map_foreach_reverse(name, m, i, p)                                                     \
    for((p) = llrb_map_rbegin_##name((m), (i)); (p); (p) = llrb_map_next_##name(i))

/*!
 * \brief LLRB_MAP_DECLARE로 선언한 함수를 정의한다
 *        defines the functions declared with LLRB_MAP_DECLARE
 *
 * \param name DECLARE에 준 이름
 *             the name given to DECLARE
 * \param K 키 타입
 *          the key type
 * \param V 값 타입
 *          the value type
 * \param default_compare init에 비교 함수를 주지 않을 때 쓸 기본 키 비교 함수. NULL 가능
 *                        the default key compare function used when no compare function is given
 *                        to init. may be NULL
 */
#define LLRB_MAP_DEFINE(name, K, V, default_compare)                                                \
    /*!                                                                                             \
     * \brief 노드 안의 원소 주소를 구한다                                                          \
     *        gets the address of the element within a node                                         \
     *                                                                                              \
     * \param n 대상 노드                                                                           \
     *          the target node                                                                     \
     * \return 원소의 주소, n이 NULL이면 NULL                                                       \
     *         the address of the element, or NULL if n is NULL                                     \
     */                                                                                             \
    static llrb_map_entry_##name* llrb_map_data_##name(llrb_node* n);                               \
                                                                                                    \
    /*!                                                                                             \
     * \brief 원소를 복사한 새 노드를 만든다                                                        \
     *        creates a new node holding a copy of the element                                      \
     *                                                                                              \
     * \param data 복사할 원소의 주소(const llrb_map_entry_##name*)                                 \
     *             the address of the element to copy (const llrb_map_entry_##name*)                \
     * \return 새 노드, 할당에 실패하면 NULL                                                        \
     *         the new node, or NULL if allocation fails                                            \
     */                                                                                             \
    static llrb_node* llrb_map_create_##name(const void* data);                                     \
                                                                                                    \
    /*!                                                                                             \
     * \brief 키와 값을 해제 함수에 넘기고 노드를 해제한다                                          \
     *        passes the key and value to the deallocation functions and frees the node             \
     *                                                                                              \
     * \param m 대상 map                                                                            \
     *          the target map                                                                      \
     * \param n 해제할 노드                                                                         \
     *          the node to free                                                                    \
     */                                                                                             \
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

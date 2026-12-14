/*!
 * \file set.h
 *
 * \brief LLRB 트리 기반 set. 원소 타입마다 DECLARE와 DEFINE 매크로로 만듦
 *        LLRB tree based set. create one for each element type with the DECLARE and DEFINE macros
 */

#ifndef LLRB_SET_H
#define LLRB_SET_H

#include <stddef.h>
#include <stdlib.h>

#include "llrb/tree.h"

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * \brief 원소 타입이 T인 set의 타입과 함수를 선언한다
 *        declares the types and functions of a set whose element type is T
 *
 * \param name 타입과 함수 이름 끝에 붙일 이름
 *             the name appended to the type and function names
 * \param T 원소 타입
 *          the element type
 */
#define LLRB_SET_DECLARE(name, T)                                                                   \
    /* 공통 코드의 타입과 포인터를 서로 변환할 수 있도록 base는 맨 앞에 */                          \
    /* base comes first so that types and pointers can be converted to and from the common code */  \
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
    /* modifying the set invalidates all iterators except the one passed to erase */                \
    typedef struct llrb_set_iter_##name                                                             \
    {                                                                                               \
        llrb_iter base;                                                                             \
    } llrb_set_iter_##name;                                                                         \
                                                                                                    \
    /*!                                                                                             \
     * \brief set을 빈 상태로 초기화한다                                                            \
     *        initializes an empty set                                                              \
     *                                                                                              \
     * \param s 초기화할 set                                                                        \
     *          the set to initialize                                                               \
     * \param compare 원소 비교 함수. NULL이면 DEFINE에 준 기본 비교 함수 사용                      \
     *                the element compare function.                                                 \
     *                uses the default compare function given to DEFINE if NULL                     \
     * \param free_data 원소를 버릴 때 원소의 주소로 부를 해제 함수. NULL이면 부르지 않음           \
     *                  the deallocation function called with the address of an element when it is  \
     *                  discarded. not called if NULL                                               \
     * \return 성공하면 0, s가 NULL이거나 쓸 비교 함수가 없으면 LLRB_EINVAL                         \
     *         0 on success, and LLRB_EINVAL if s is NULL or there is no compare function to use    \
     */                                                                                             \
    int llrb_set_init_##name(llrb_set_##name* s, int (*compare)(const void*, const void*),          \
            void (*free_data)(void*));                                                              \
                                                                                                    \
    /*!                                                                                             \
     * \brief 다 쓴 set의 모든 원소를 버린다                                                        \
     *        discards all elements of a set that is no longer used                                 \
     *                                                                                              \
     * \param s 대상 set                                                                            \
     *          the target set                                                                      \
     */                                                                                             \
    void llrb_set_destroy_##name(llrb_set_##name* s);                                               \
                                                                                                    \
    /*!                                                                                             \
     * \brief 원소를 넣는다                                                                         \
     *        inserts an element                                                                    \
     *                                                                                              \
     * \param s 대상 set                                                                            \
     *          the target set                                                                      \
     * \param data 넣을 원소. 넣지 못한 원소의 해제는 호출한 쪽 몫                                  \
     *             the element to insert.                                                           \
     *             the caller is responsible for freeing an element that was not inserted           \
     * \return 넣었으면 1, 이미 있으면 0, 할당에 실패하면 LLRB_ENOMEM, s가 NULL이면 LLRB_EINVAL     \
     *         1 if inserted, 0 if already present, LLRB_ENOMEM if allocation fails,                \
     *         and LLRB_EINVAL if s is NULL                                                         \
     */                                                                                             \
    int llrb_set_insert_##name(llrb_set_##name* s, T data);                                         \
                                                                                                    \
    /*!                                                                                             \
     * \brief 원소를 지운다                                                                         \
     *        removes an element                                                                    \
     *                                                                                              \
     * \param s 대상 set                                                                            \
     *          the target set                                                                      \
     * \param data 지울 원소와 같은 값                                                              \
     *             A value equal to the element to remove                                           \
     * \return 지웠으면 1, 없으면 0, s가 NULL이면 LLRB_EINVAL                                       \
     *         1 if removed, 0 if not found, and LLRB_EINVAL if s is NULL                           \
     */                                                                                             \
    int llrb_set_remove_##name(llrb_set_##name* s, const T data);                                   \
                                                                                                    \
    /*!                                                                                             \
     * \brief 반복자가 가리키는 원소를 지우고 반복자를 다음 원소로 옮긴다                           \
     *        removes the element the iterator points to and moves the iterator to the next element \
     *                                                                                              \
     * \param s 대상 set                                                                            \
     *          the target set                                                                      \
     * \param i 지울 원소를 가리키는 반복자                                                         \
     *          the iterator pointing to the element to remove                                      \
     * \return 지웠으면 1, 반복자가 끝났으면 0, 인자가 NULL이면 LLRB_EINVAL                         \
     *         1 if removed, 0 if the iterator is at the end,                                       \
     *         and LLRB_EINVAL if an argument is NULL                                               \
     */                                                                                             \
    int llrb_set_erase_##name(llrb_set_##name* s, llrb_set_iter_##name* i);                         \
                                                                                                    \
    /*!                                                                                             \
     * \brief 모든 원소를 지운다                                                                    \
     *        removes all elements                                                                  \
     *                                                                                              \
     * \param s 대상 set                                                                            \
     *          the target set                                                                      \
     */                                                                                             \
    void llrb_set_clear_##name(llrb_set_##name* s);                                                 \
                                                                                                    \
    /*!                                                                                             \
     * \brief 원소를 찾는다                                                                         \
     *        finds an element                                                                      \
     *                                                                                              \
     * \param s 대상 set                                                                            \
     *          the target set                                                                      \
     * \param data 찾을 값                                                                          \
     *             the value to find                                                                \
     * \param i 찾은 원소부터 순회할 반복자. NULL이면 쓰지 않음                                     \
     *          the iterator to traverse from the found element. not used if NULL                   \
     * \return 찾은 원소의 주소, 없으면 NULL                                                        \
     *         the address of the found element, or NULL if not found                               \
     */                                                                                             \
    T const* llrb_set_find_##name(const llrb_set_##name* s, const T data, llrb_set_iter_##name* i); \
                                                                                                    \
    /*!                                                                                             \
     * \brief 가장 작은 원소를 구한다                                                               \
     *        gets the smallest element                                                             \
     *                                                                                              \
     * \param s 대상 set                                                                            \
     *          the target set                                                                      \
     * \return 가장 작은 원소의 주소, 비어 있으면 NULL                                              \
     *         the address of the smallest element, or NULL if empty                                \
     */                                                                                             \
    T const* llrb_set_min_##name(const llrb_set_##name* s);                                         \
                                                                                                    \
    /*!                                                                                             \
     * \brief 가장 큰 원소를 구한다                                                                 \
     *        gets the largest element                                                              \
     *                                                                                              \
     * \param s 대상 set                                                                            \
     *          the target set                                                                      \
     * \return 가장 큰 원소의 주소, 비어 있으면 NULL                                                \
     *         the address of the largest element, or NULL if empty                                 \
     */                                                                                             \
    T const* llrb_set_max_##name(const llrb_set_##name* s);                                         \
                                                                                                    \
    /*!                                                                                             \
     * \brief 원소가 있는지 확인한다                                                                \
     *        checks whether an element exists                                                      \
     *                                                                                              \
     * \param s 대상 set                                                                            \
     *          the target set                                                                      \
     * \param data 찾을 값                                                                          \
     *             the value to find                                                                \
     * \return 있으면 1, 없으면 0                                                                   \
     *         1 if present, and 0 otherwise                                                        \
     */                                                                                             \
    int llrb_set_contains_##name(const llrb_set_##name* s, const T data);                           \
                                                                                                    \
    /*!                                                                                             \
     * \brief 원소 수를 구한다                                                                      \
     *        gets the number of elements                                                           \
     *                                                                                              \
     * \param s 대상 set                                                                            \
     *          the target set                                                                      \
     * \return 원소 수, s가 NULL이면 0                                                              \
     *         the number of elements, or 0 if s is NULL                                            \
     */                                                                                             \
    size_t llrb_set_size_##name(const llrb_set_##name* s);                                          \
                                                                                                    \
    /*!                                                                                             \
     * \brief set이 비어 있는지 확인한다                                                            \
     *        checks whether the set is empty                                                       \
     *                                                                                              \
     * \param s 대상 set                                                                            \
     *          the target set                                                                      \
     * \return 비어 있으면 1, 아니거나 s가 NULL이면 0                                               \
     *         1 if empty, and 0 if not empty or s is NULL                                          \
     */                                                                                             \
    int llrb_set_empty_##name(const llrb_set_##name* s);                                            \
                                                                                                    \
    /*!                                                                                             \
     * \brief 반복자를 첫 원소에 둔다                                                               \
     *        places the iterator at the first element                                              \
     *                                                                                              \
     * \param s 대상 set                                                                            \
     *          the target set                                                                      \
     * \param i 초기화할 반복자                                                                     \
     *          the iterator to initialize                                                          \
     * \return 첫 원소의 주소, 비어 있으면 NULL                                                     \
     *         the address of the first element, or NULL if empty                                   \
     */                                                                                             \
    T const* llrb_set_begin_##name(const llrb_set_##name* s, llrb_set_iter_##name* i);              \
                                                                                                    \
    /*!                                                                                             \
     * \brief 반복자를 마지막 원소에 두고 역순으로 순회하게 한다                                    \
     *        places the iterator at the last element to traverse in reverse order                  \
     *                                                                                              \
     * \param s 대상 set                                                                            \
     *          the target set                                                                      \
     * \param i 초기화할 반복자                                                                     \
     *          the iterator to initialize                                                          \
     * \return 마지막 원소의 주소, 비어 있으면 NULL                                                 \
     *         the address of the last element, or NULL if empty                                    \
     */                                                                                             \
    T const* llrb_set_rbegin_##name(const llrb_set_##name* s, llrb_set_iter_##name* i);             \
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
    T const* llrb_set_current_##name(const llrb_set_iter_##name* i);                                \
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
    T const* llrb_set_next_##name(llrb_set_iter_##name* i);

/*!
 * \brief set의 모든 원소를 순서대로 방문한다
 *        visits all elements of the set in order
 *
 * \param name DECLARE에 준 이름
 *             the name given to DECLARE
 * \param s 대상 set
 *          the target set
 * \param i 순회에 쓸 반복자의 주소(llrb_set_iter_##name*)
 *          the address of the iterator used for the traversal (llrb_set_iter_##name*)
 * \param p 원소의 주소를 받을 변수(T const*)
 *          the variable that receives the address of each element (T const*)
 */
#define llrb_set_foreach(name, s, i, p)                                                             \
    for((p) = llrb_set_begin_##name((s), (i)); (p); (p) = llrb_set_next_##name(i))

/*!
 * \brief set의 모든 원소를 역순으로 방문한다
 *        visits all elements of the set in reverse order
 *
 * \param name DECLARE에 준 이름
 *             the name given to DECLARE
 * \param s 대상 set
 *          the target set
 * \param i 순회에 쓸 반복자의 주소(llrb_set_iter_##name*)
 *          the address of the iterator used for the traversal (llrb_set_iter_##name*)
 * \param p 원소의 주소를 받을 변수(T const*)
 *          the variable that receives the address of each element (T const*)
 */
#define llrb_set_foreach_reverse(name, s, i, p)                                                     \
    for((p) = llrb_set_rbegin_##name((s), (i)); (p); (p) = llrb_set_next_##name(i))

/*!
 * \brief LLRB_SET_DECLARE로 선언한 함수를 정의한다
 *        defines the functions declared with LLRB_SET_DECLARE
 *
 * \param name DECLARE에 준 이름
 *             the name given to DECLARE
 * \param T 원소 타입
 *          the element type
 * \param default_compare init에 비교 함수를 주지 않을 때 쓸 기본 비교 함수. NULL 가능
 *                        the default compare function used when no compare function is given to
 *                        init. may be NULL
 */
#define LLRB_SET_DEFINE(name, T, default_compare)                                                   \
    /*!                                                                                             \
     * \brief 노드 안의 원소 주소를 구한다                                                          \
     *        gets the address of the element within a node                                         \
     *                                                                                              \
     * \param n 대상 노드                                                                           \
     *          the target node                                                                     \
     * \return 원소의 주소, n이 NULL이면 NULL                                                       \
     *         the address of the element, or NULL if n is NULL                                     \
     */                                                                                             \
    static T const* llrb_set_data_##name(const llrb_node* n);                                       \
                                                                                                    \
    /*!                                                                                             \
     * \brief 원소를 복사한 새 노드를 만든다                                                        \
     *        creates a new node holding a copy of the element                                      \
     *                                                                                              \
     * \param data 복사할 원소의 주소(T const*)                                                     \
     *             the address of the element to copy (T const*)                                    \
     * \return 새 노드, 할당에 실패하면 NULL                                                        \
     *         the new node, or NULL if allocation fails                                            \
     */                                                                                             \
    static llrb_node* llrb_set_create_##name(const void* data);                                     \
                                                                                                    \
    /*!                                                                                             \
     * \brief 원소를 해제 함수에 넘기고 노드를 해제한다                                             \
     *        passes the element to the deallocation function and frees the node                    \
     *                                                                                              \
     * \param s 대상 set                                                                            \
     *          the target set                                                                      \
     * \param n 해제할 노드                                                                         \
     *          the node to free                                                                    \
     */                                                                                             \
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

// 미리 정의된 set 타입
// predefined set types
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

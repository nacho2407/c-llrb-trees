/*!
 * \file tree.h
 *
 * \brief set과 map이 함께 쓰는 LLRB 트리 공통 코드와 기본 비교 함수
 *        common LLRB tree code shared by set and map, and the default compare functions
 */

#ifndef LLRB_TREE_H
#define LLRB_TREE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
// llrb_node의 색
// llrb_node color
#define LLRB_RED 1
#define LLRB_BLACK 0

// 반복자 스택의 크기. size_t가 64비트 이하인 시스템 가정
// size of the iterator stack. assumes a system where size_t is at most 64 bits wide
#define LLRB_ITER_STACK_SIZE 128

#if SIZE_MAX > 0xFFFFFFFFFFFFFFFF
#error "LLRB_ITER_STACK_SIZE assumes that size_t is at most 64 bits wide"
#endif

// llrb_iter의 방향
// llrb_iter direction
#define LLRB_FORWARD 1
#define LLRB_REVERSE 0

// 메모리 할당 실패
// memory allocation failure
#define LLRB_ENOMEM (-1)

// 잘못된 인자
// invalid argument
#define LLRB_EINVAL (-2)

/*!
 * \brief set과 map의 노드가 맨 앞에 두는 공통 노드
 *        common node placed at the beginning of set and map nodes
 */
typedef struct llrb_node
{
    int color;

    struct llrb_node* left;
    struct llrb_node* right;
} llrb_node;

/*!
 * \brief set과 map이 감싸는 타입 무관 공통 트리
 *        type-independent common tree wrapped by set and map
 */
typedef struct llrb_tree
{
    llrb_node* root;

    size_t size;

    int (*compare)(const void*, const void*);

    // 노드 안에서 데이터의 위치
    // position of the data within a node
    size_t offset;
} llrb_tree;

// 트리를 수정하면 erase에 넘긴 반복자를 뺀 모든 반복자 무효
// modifying the tree invalidates all iterators except the one passed to erase
typedef struct llrb_iter
{
    // 방문할 노드의 스택. 맨 위가 현재 노드
    // stack of nodes to visit. the top is the current node
    llrb_node* stack[LLRB_ITER_STACK_SIZE];

    // 스택에 쌓인 노드 수. 0이면 순회 끝
    // number of nodes on the stack. 0 means the traversal is over
    size_t depth;

    int direction;
} llrb_iter;

/*!
 * \brief 두 int 값을 오름차순으로 비교한다
 *        compares two int values in ascending order
 *
 * \param a 첫 번째 값(const int*)
 *          the first value (const int*)
 * \param b 두 번째 값(const int*)
 *          the second value (const int*)
 * \return a가 b보다 작으면 음수, 같으면 0, 크면 양수
 *         A negative number if a is less than b, 0 if they are equal,
 *         and a positive number if a is greater than b
 */
int llrb_compare_i(const void* a, const void* b);

/*!
 * \brief 두 unsigned int 값을 오름차순으로 비교한다
 *        compares two unsigned int values in ascending order
 *
 * \param a 첫 번째 값(const unsigned int*)
 *          the first value (const unsigned int*)
 * \param b 두 번째 값(const unsigned int*)
 *          the second value (const unsigned int*)
 * \return a가 b보다 작으면 음수, 같으면 0, 크면 양수
 *         A negative number if a is less than b, 0 if they are equal,
 *         and a positive number if a is greater than b
 */
int llrb_compare_u(const void* a, const void* b);

/*!
 * \brief 두 long long int 값을 오름차순으로 비교한다
 *        compares two long long int values in ascending order
 *
 * \param a 첫 번째 값(const long long int*)
 *          the first value (const long long int*)
 * \param b 두 번째 값(const long long int*)
 *          the second value (const long long int*)
 * \return a가 b보다 작으면 음수, 같으면 0, 크면 양수
 *         A negative number if a is less than b, 0 if they are equal,
 *         and a positive number if a is greater than b
 */
int llrb_compare_ll(const void* a, const void* b);

/*!
 * \brief 두 float 값을 오름차순으로 비교한다
 *        compares two float values in ascending order
 *
 * \param a 첫 번째 값(const float*)
 *          the first value (const float*)
 * \param b 두 번째 값(const float*)
 *          the second value (const float*)
 * \return a가 b보다 작으면 음수, 같으면 0, 크면 양수
 *         A negative number if a is less than b, 0 if they are equal,
 *         and a positive number if a is greater than b
 */
int llrb_compare_f(const void* a, const void* b);

/*!
 * \brief 두 double 값을 오름차순으로 비교한다
 *        compares two double values in ascending order
 *
 * \param a 첫 번째 값(const double*)
 *          the first value (const double*)
 * \param b 두 번째 값(const double*)
 *          the second value (const double*)
 * \return a가 b보다 작으면 음수, 같으면 0, 크면 양수
 *         A negative number if a is less than b, 0 if they are equal,
 *         and a positive number if a is greater than b
 */
int llrb_compare_d(const void* a, const void* b);

/*!
 * \brief 두 char 값을 오름차순으로 비교한다
 *        compares two char values in ascending order
 *
 * \param a 첫 번째 값(const char*)
 *          the first value (const char*)
 * \param b 두 번째 값(const char*)
 *          the second value (const char*)
 * \return a가 b보다 작으면 음수, 같으면 0, 크면 양수
 *         A negative number if a is less than b, 0 if they are equal,
 *         and a positive number if a is greater than b
 */
int llrb_compare_c(const void* a, const void* b);

/*!
 * \brief 두 문자열을 strcmp로 비교한다
 *        compares two strings with strcmp
 *
 * \param a 첫 번째 문자열의 주소(char* const*)
 *          the address of the first string (char* const*)
 * \param b 두 번째 문자열의 주소(char* const*)
 *          the address of the second string (char* const*)
 * \return a가 b보다 앞이면 음수, 같으면 0, 뒤면 양수
 *         A negative number if a comes before b, 0 if they are equal,
 *         and a positive number if a comes after b
 */
int llrb_compare_s(const void* a, const void* b);

/*!
 * \brief 두 포인터를 주소 값으로 비교한다
 *        compares two pointers by their address values
 *
 * \param a 첫 번째 포인터의 주소(void* const*)
 *          the address of the first pointer (void* const*)
 * \param b 두 번째 포인터의 주소(void* const*)
 *          the address of the second pointer (void* const*)
 * \return a가 b보다 작으면 음수, 같으면 0, 크면 양수
 *         A negative number if a is less than b, 0 if they are equal,
 *         and a positive number if a is greater than b
 */
int llrb_compare_v(const void* a, const void* b);

// set과 map이 쓰는 타입 무관 공통 함수. **사용자 코드에서 직접 부르지 않음**
// type-independent common functions used by set and map.
// **do not call them directly from user code**

/*!
 * \brief 빈 트리로 초기화한다
 *        initializes an empty tree
 *
 * \param t 초기화할 트리
 *          the tree to initialize
 * \param compare 데이터 비교 함수
 *                the data compare function
 * \param offset 노드의 시작에서 데이터까지의 바이트 수
 *               the number of bytes from the start of a node to its data
 */
static inline void llrb_tree_init(llrb_tree* t, int (*compare)(const void*, const void*),
        size_t offset);

/*!
 * \brief 데이터를 넣는다
 *        inserts data
 *
 * \param t 대상 트리
 *          the target tree
 * \param data 넣을 데이터의 주소
 *             the address of the data to insert
 * \param create 같은 데이터가 없을 때만 불러 새 노드를 만들 함수
 *               the function that creates a new node, called only when no equal data exists
 * \return 넣었으면 1, 이미 있으면 0, 노드를 만들지 못하면 LLRB_ENOMEM, t가 NULL이면 LLRB_EINVAL
 *         1 if inserted, 0 if already present, LLRB_ENOMEM if a node cannot be created,
 *         and LLRB_EINVAL if t is NULL
 */
static inline int llrb_tree_insert(llrb_tree* t, const void* data,
        llrb_node* (*create)(const void*));

/*!
 * \brief 키와 같은 노드를 트리에서 떼어 낸다
 *        detaches the node equal to the key from the tree
 *
 * \param t 대상 트리
 *          the target tree
 * \param key 찾을 키의 주소
 *            the address of the key to find
 * \return 떼어 낸 노드, 없으면 NULL. 노드 해제는 호출한 쪽 몫
 *         the detached node, or NULL if not found. the caller is responsible for freeing the node
 */
static inline llrb_node* llrb_tree_remove(llrb_tree* t, const void* key);

/*!
 * \brief 반복자가 가리키는 노드를 떼어 내고 반복자를 다음 노드로 옮긴다
 *        detaches the node the iterator points to and moves the iterator to the next node
 *
 * \param t 대상 트리
 *          the target tree
 * \param i 대상 반복자
 *          the target iterator
 * \return 떼어 낸 노드, 없으면 NULL. 노드 해제는 호출한 쪽 몫
 *         the detached node, or NULL if not found. the caller is responsible for freeing the node
 */
static inline llrb_node* llrb_tree_erase(llrb_tree* t, llrb_iter* i);

/*!
 * \brief 트리를 비울 때 균형을 맞추지 않고 노드 하나를 떼어 낸다
 *        detaches one node without rebalancing, for emptying the tree
 *
 * \param t 대상 트리
 *          the target tree
 * \return 떼어 낸 노드, 트리가 비어 있으면 NULL
 *         the detached node, or NULL if the tree is empty
 */
static inline llrb_node* llrb_tree_detach(llrb_tree* t);

/*!
 * \brief 키와 같은 노드를 찾는다
 *        finds the node equal to the key
 *
 * \param t 대상 트리
 *          the target tree
 * \param key 찾을 키의 주소
 *            the address of the key to find
 * \param i 찾은 노드부터 정방향으로 순회할 반복자. NULL이면 쓰지 않음
 *          the iterator to traverse forward from the found node. not used if NULL
 * \return 찾은 노드, 없으면 NULL
 *         the found node, or NULL if not found
 */
static inline llrb_node* llrb_tree_find(const llrb_tree* t, const void* key, llrb_iter* i);

/*!
 * \brief 가장 작은 노드를 찾는다
 *        finds the smallest node
 *
 * \param t 대상 트리
 *          the target tree
 * \return 가장 작은 노드, 트리가 비어 있으면 NULL
 *         the smallest node, or NULL if the tree is empty
 */
static inline llrb_node* llrb_tree_min(const llrb_tree* t);

/*!
 * \brief 가장 큰 노드를 찾는다
 *        finds the largest node
 *
 * \param t 대상 트리
 *          the target tree
 * \return 가장 큰 노드, 트리가 비어 있으면 NULL
 *         the largest node, or NULL if the tree is empty
 */
static inline llrb_node* llrb_tree_max(const llrb_tree* t);

/*!
 * \brief 반복자를 정방향 순회의 처음에 둔다
 *        places the iterator at the start of a forward traversal
 *
 * \param t 대상 트리
 *          the target tree
 * \param i 초기화할 반복자
 *          the iterator to initialize
 * \return 첫 노드, 트리가 비어 있으면 NULL
 *         the first node, or NULL if the tree is empty
 */
static inline llrb_node* llrb_tree_begin(const llrb_tree* t, llrb_iter* i);

/*!
 * \brief 반복자를 역방향 순회의 처음에 둔다
 *        places the iterator at the start of a reverse traversal
 *
 * \param t 대상 트리
 *          the target tree
 * \param i 초기화할 반복자
 *          the iterator to initialize
 * \return 마지막 노드, 트리가 비어 있으면 NULL
 *         the last node, or NULL if the tree is empty
 */
static inline llrb_node* llrb_tree_rbegin(const llrb_tree* t, llrb_iter* i);

/*!
 * \brief 반복자가 가리키는 노드를 구한다
 *        gets the node the iterator points to
 *
 * \param i 대상 반복자
 *          the target iterator
 * \return 현재 노드, 순회가 끝났으면 NULL
 *         the current node, or NULL if the traversal is over
 */
static inline llrb_node* llrb_tree_current(const llrb_iter* i);

/*!
 * \brief 반복자를 다음 노드로 옮긴다
 *        moves the iterator to the next node
 *
 * \param i 대상 반복자
 *          the target iterator
 * \return 옮긴 뒤의 노드, 순회가 끝나면 NULL
 *         the node after the move, or NULL when the traversal ends
 */
static inline llrb_node* llrb_tree_next(llrb_iter* i);

/*!
 * \brief 노드 안의 데이터 주소를 구한다
 *        gets the address of the data within a node
 *
 * \param t 대상 트리
 *          the target tree
 * \param n 대상 노드
 *          the target node
 * \return 데이터의 주소
 *         the address of the data
 */
static inline const void* llrb_tree_data(const llrb_tree* t, const llrb_node* n);

/*!
 * \brief 빨간 노드인지 확인한다
 *        checks whether a node is red
 *
 * \param n 대상 노드. NULL은 검은 노드로 취급
 *          the target node. NULL is treated as a black node
 * \return 빨간 노드이면 0이 아닌 값, 아니면 0
 *         A nonzero value if the node is red, and 0 otherwise
 */
static inline int llrb_tree_is_red(const llrb_node* n);

/*!
 * \brief 서브트리를 왼쪽으로 회전한다
 *        rotates the subtree to the left
 *
 * \param n 서브트리의 루트
 *          the root of the subtree
 * \return 새 서브트리의 루트. 오른쪽 자식이 없으면 n
 *         the new root of the subtree. n if there is no right child
 */
static inline llrb_node* llrb_tree_rotate_left(llrb_node* n);

/*!
 * \brief 두 노드의 색을 맞바꾼다
 *        swaps the colors of two nodes
 *
 * \param first 첫 번째 노드
 *              the first node
 * \param second 두 번째 노드
 *               the second node
 */
static inline void llrb_tree_change_color(llrb_node* first, llrb_node* second);

/*!
 * \brief 오른쪽 빨간 링크를 왼쪽으로 기울인다
 *        leans a right red link to the left
 *
 * \param n 서브트리의 루트
 *          the root of the subtree
 * \return 새 서브트리의 루트
 *         the new root of the subtree
 */
static inline llrb_node* llrb_tree_lean_left(llrb_node* n);

/*!
 * \brief 서브트리를 오른쪽으로 회전한다
 *        rotates the subtree to the right
 *
 * \param n 서브트리의 루트
 *          the root of the subtree
 * \return 새 서브트리의 루트. 왼쪽 자식이 없으면 n
 *         the new root of the subtree. n if there is no left child
 */
static inline llrb_node* llrb_tree_rotate_right(llrb_node* n);

/*!
 * \brief 왼쪽 빨간 링크를 오른쪽으로 기울인다
 *        leans a left red link to the right
 *
 * \param n 서브트리의 루트
 *          the root of the subtree
 * \return 새 서브트리의 루트
 *         the new root of the subtree
 */
static inline llrb_node* llrb_tree_lean_right(llrb_node* n);

/*!
 * \brief 노드와 두 자식의 색을 뒤집는다
 *        flips the colors of a node and its two children
 *
 * \param n 대상 노드
 *          the target node
 * \return n
 */
static inline llrb_node* llrb_tree_flip_color(llrb_node* n);

/*!
 * \brief 올라오는 길에 서브트리를 LLRB 규칙에 맞게 고친다
 *        restores the LLRB rules for the subtree on the way up
 *
 * \param n 서브트리의 루트
 *          the root of the subtree
 * \return 새 서브트리의 루트
 *         the new root of the subtree
 */
static inline llrb_node* llrb_tree_adjust(llrb_node* n);

/*!
 * \brief 서브트리에 데이터를 넣는다
 *        inserts data into the subtree
 *
 * \param t 대상 트리
 *          the target tree
 * \param n 서브트리의 루트
 *          the root of the subtree
 * \param data 넣을 데이터의 주소
 *             the address of the data to insert
 * \param create 새 노드를 만들 함수
 *               the function that creates a new node
 * \param[out] result 넣었으면 1, 노드를 만들지 못하면 LLRB_ENOMEM. 이미 있으면 그대로 둠
 *                    1 if inserted, and LLRB_ENOMEM if a node cannot be created.
 *                    left unchanged if already present
 * \return 새 서브트리의 루트
 *         the new root of the subtree
 */
static inline llrb_node* llrb_tree_insert_node(const llrb_tree* t, llrb_node* n, const void* data,
        llrb_node* (*create)(const void*), int* result);

/*!
 * \brief 왼쪽으로 내려갈 수 있도록 빨간 노드를 왼쪽으로 옮긴다
 *        moves a red node to the left so that the search can go down to the left
 *
 * \param n 서브트리의 루트
 *          the root of the subtree
 * \return 새 서브트리의 루트
 *         the new root of the subtree
 */
static inline llrb_node* llrb_tree_move_red_left(llrb_node* n);

/*!
 * \brief 오른쪽으로 내려갈 수 있도록 빨간 노드를 오른쪽으로 옮긴다
 *        moves a red node to the right so that the search can go down to the right
 *
 * \param n 서브트리의 루트
 *          the root of the subtree
 * \return 새 서브트리의 루트
 *         the new root of the subtree
 */
static inline llrb_node* llrb_tree_move_red_right(llrb_node* n);

/*!
 * \brief 서브트리에서 가장 작은 노드를 찾는다
 *        finds the smallest node in the subtree
 *
 * \param n 서브트리의 루트. NULL이 아니어야 함
 *          the root of the subtree. must not be NULL
 * \return 가장 작은 노드
 *         the smallest node
 */
static inline llrb_node* llrb_tree_get_min(llrb_node* n);

/*!
 * \brief 서브트리에서 가장 작은 노드를 떼어 낸다
 *        detaches the smallest node from the subtree
 *
 * \param n 서브트리의 루트
 *          the root of the subtree
 * \param[out] detached 떼어 낸 노드
 *                      the detached node
 * \return 새 서브트리의 루트
 *         the new root of the subtree
 */
static inline llrb_node* llrb_tree_erase_min(llrb_node* n, llrb_node** detached);

/*!
 * \brief 서브트리에서 키와 같은 노드를 떼어 낸다
 *        detaches the node equal to the key from the subtree
 *
 * \param t 대상 트리
 *          the target tree
 * \param n 서브트리의 루트
 *          the root of the subtree
 * \param key 찾을 키의 주소
 *            the address of the key to find
 * \param[out] removed 떼어 낸 노드. 없으면 그대로 둠
 *                     the detached node. left unchanged if not found
 * \return 새 서브트리의 루트
 *         the new root of the subtree
 */
static inline llrb_node* llrb_tree_erase_node(const llrb_tree* t, llrb_node* n, const void* key,
        llrb_node** removed);

/*!
 * \brief 서브트리에서 가장 큰 노드를 찾는다
 *        finds the largest node in the subtree
 *
 * \param n 서브트리의 루트. NULL이 아니어야 함
 *          the root of the subtree. must not be NULL
 * \return 가장 큰 노드
 *         the largest node
 */
static inline llrb_node* llrb_tree_get_max(llrb_node* n);

/*!
 * \brief 노드와 그 왼쪽 자손을 반복자 스택에 쌓는다
 *        pushes a node and its left descendants onto the iterator stack
 *
 * \param i 대상 반복자
 *          the target iterator
 * \param n 시작 노드
 *          the starting node
 */
static inline void llrb_tree_push_left(llrb_iter* i, llrb_node* n);

/*!
 * \brief 노드와 그 오른쪽 자손을 반복자 스택에 쌓는다
 *        pushes a node and its right descendants onto the iterator stack
 *
 * \param i 대상 반복자
 *          the target iterator
 * \param n 시작 노드
 *          the starting node
 */
static inline void llrb_tree_push_right(llrb_iter* i, llrb_node* n);

/*!
 * \brief 키와 같은 노드를 찾고, 그 노드부터 순회하도록 반복자를 맞춘다
 *        finds the node equal to the key and sets up the iterator to traverse from that node
 *
 * \param t 대상 트리
 *          the target tree
 * \param key 찾을 키의 주소
 *            the address of the key to find
 * \param direction 순회 방향(LLRB_FORWARD 또는 LLRB_REVERSE)
 *                  the traversal direction (LLRB_FORWARD or LLRB_REVERSE)
 * \param i 맞출 반복자. NULL이면 찾기만 함
 *          the iterator to set up. only searches if NULL
 * \return 찾은 노드, 없으면 NULL
 *         the found node, or NULL if not found
 */
static inline llrb_node* llrb_tree_seek(const llrb_tree* t, const void* key, int direction,
        llrb_iter* i);

/*!
 * \brief 반복자를 옮기지 않고 다음 노드를 구한다
 *        gets the next node without moving the iterator
 *
 * \param i 대상 반복자. 현재 노드가 있어야 함
 *          the target iterator. must have a current node
 * \return 다음 노드, 없으면 NULL
 *         the next node, or NULL if there is none
 */
static inline llrb_node* llrb_tree_peek(const llrb_iter* i);

static inline void llrb_tree_init(llrb_tree* t, int (*compare)(const void*, const void*),
        size_t offset)
{
    t->root = NULL;
    t->size = 0;
    t->compare = compare;
    t->offset = offset;
}

static inline int llrb_tree_insert(llrb_tree* t, const void* data,
        llrb_node* (*create)(const void*))
{
    if(!t) {
        return LLRB_EINVAL;
    }

    int result = 0;

    t->root = llrb_tree_insert_node(t, t->root, data, create, &result);

    if(t->root) {
        t->root->color = LLRB_BLACK;
    }

    if(result == 1) {
        t->size++;
    }

    return result;
}

static inline llrb_node* llrb_tree_remove(llrb_tree* t, const void* key)
{
    if(!t || !t->root) {
        return NULL;
    }

    llrb_node* removed = NULL;

    t->root = llrb_tree_erase_node(t, t->root, key, &removed);

    if(t->root) {
        t->root->color = LLRB_BLACK;
    }

    if(removed) {
        t->size--;
    }

    return removed;
}

static inline llrb_node* llrb_tree_erase(llrb_tree* t, llrb_iter* i)
{
    if(!t || !i) {
        return NULL;
    }

    llrb_node* current = llrb_tree_current(i);

    if(!current) {
        return NULL;
    }

    llrb_node* following = llrb_tree_peek(i);
    llrb_node* removed = llrb_tree_remove(t, llrb_tree_data(t, current));

    // 다음 노드는 자리만 바뀌고 해제되지 않으므로 그 데이터로 다시 찾음
    // the next node only changes position and is not freed, so search again with its data
    if(following) {
        llrb_tree_seek(t, llrb_tree_data(t, following), i->direction, i);
    } else {
        i->depth = 0;
    }

    return removed;
}

static inline llrb_node* llrb_tree_detach(llrb_tree* t)
{
    if(!t || !t->root) {
        return NULL;
    }

    // 루트에 왼쪽 자식이 없을 때까지 오른쪽으로 회전한 뒤 루트를 떼어 냄. 트리를 비울 때만 사용
    // rotate right until the root has no left child, then detach the root.
    // used only when emptying the tree
    llrb_node* n = t->root;

    while(n->left) {
        n = llrb_tree_rotate_right(n);
    }

    t->root = n->right;
    t->size--;

    return n;
}

static inline llrb_node* llrb_tree_find(const llrb_tree* t, const void* key, llrb_iter* i)
{
    return llrb_tree_seek(t, key, LLRB_FORWARD, i);
}

static inline llrb_node* llrb_tree_min(const llrb_tree* t)
{
    if(!t || !t->root) {
        return NULL;
    } else {
        return llrb_tree_get_min(t->root);
    }
}

static inline llrb_node* llrb_tree_max(const llrb_tree* t)
{
    if(!t || !t->root) {
        return NULL;
    } else {
        return llrb_tree_get_max(t->root);
    }
}

static inline llrb_node* llrb_tree_begin(const llrb_tree* t, llrb_iter* i)
{
    if(!i) {
        return NULL;
    }

    i->depth = 0;
    i->direction = LLRB_FORWARD;

    if(t) {
        llrb_tree_push_left(i, t->root);
    }

    return llrb_tree_current(i);
}

static inline llrb_node* llrb_tree_rbegin(const llrb_tree* t, llrb_iter* i)
{
    if(!i) {
        return NULL;
    }

    i->depth = 0;
    i->direction = LLRB_REVERSE;

    if(t) {
        llrb_tree_push_right(i, t->root);
    }

    return llrb_tree_current(i);
}

static inline llrb_node* llrb_tree_current(const llrb_iter* i)
{
    if(!i || i->depth == 0) {
        return NULL;
    }

    return i->stack[i->depth - 1];
}

static inline llrb_node* llrb_tree_next(llrb_iter* i)
{
    if(!i || i->depth == 0) {
        return NULL;
    }

    llrb_node* n = i->stack[--i->depth];

    if(i->direction == LLRB_FORWARD) {
        llrb_tree_push_left(i, n->right);
    } else {
        llrb_tree_push_right(i, n->left);
    }

    return llrb_tree_current(i);
}

static inline const void* llrb_tree_data(const llrb_tree* t, const llrb_node* n)
{
    return (const char*) n + t->offset;
}

static inline int llrb_tree_is_red(const llrb_node* n)
{
    return n && n->color;
}

static inline llrb_node* llrb_tree_rotate_left(llrb_node* n)
{
    if(!n->right) {
        return n;
    }

    llrb_node* new_root = n->right;

    n->right = new_root->left;
    new_root->left = n;

    return new_root;
}

static inline void llrb_tree_change_color(llrb_node* first, llrb_node* second)
{
    if(!first || !second) {
        return;
    }

    int temp = first->color;
    first->color = second->color;
    second->color = temp;
}

static inline llrb_node* llrb_tree_lean_left(llrb_node* n)
{
    llrb_tree_change_color(n, n->right);
    return llrb_tree_rotate_left(n);
}

static inline llrb_node* llrb_tree_rotate_right(llrb_node* n)
{
    if(!n->left) {
        return n;
    }

    llrb_node* new_root = n->left;

    n->left = new_root->right;
    new_root->right = n;

    return new_root;
}

static inline llrb_node* llrb_tree_lean_right(llrb_node* n)
{
    llrb_tree_change_color(n, n->left);
    return llrb_tree_rotate_right(n);
}

static inline llrb_node* llrb_tree_flip_color(llrb_node* n)
{
    n->color = !n->color;

    if(n->left) {
        n->left->color = !n->left->color;
    }

    if(n->right) {
        n->right->color = !n->right->color;
    }

    return n;
}

static inline llrb_node* llrb_tree_adjust(llrb_node* n)
{
    if(llrb_tree_is_red(n->right)) {
        if(llrb_tree_is_red(n->left)) {
            return llrb_tree_flip_color(n);
        } else {
            return llrb_tree_lean_left(n);
        }
    } else if(llrb_tree_is_red(n->left) && llrb_tree_is_red(n->left->left)) {
        return llrb_tree_flip_color(llrb_tree_lean_right(n));
    } else {
        return n;
    }
}

static inline llrb_node* llrb_tree_insert_node(const llrb_tree* t, llrb_node* n, const void* data,
        llrb_node* (*create)(const void*), int* result)
{
    if(!n) {
        llrb_node* new_node = create(data);

        if(new_node) {
            new_node->color = LLRB_RED;
            new_node->left = NULL;
            new_node->right = NULL;
        }

        *result = new_node ? 1 : LLRB_ENOMEM;

        return new_node;
    }

    int order = t->compare(data, llrb_tree_data(t, n));

    if(order < 0) {
        n->left = llrb_tree_insert_node(t, n->left, data, create, result);
    } else if(order > 0) {
        n->right = llrb_tree_insert_node(t, n->right, data, create, result);
    }

    return llrb_tree_adjust(n);
}

static inline llrb_node* llrb_tree_move_red_left(llrb_node* n)
{
    n->color = LLRB_BLACK;
    n->left->color = LLRB_RED;

    if(llrb_tree_is_red(n->right->left)) {
        n->right = llrb_tree_rotate_right(n->right);
        n = llrb_tree_rotate_left(n);
    } else {
        n->right->color = LLRB_RED;
    }

    return n;
}

static inline llrb_node* llrb_tree_move_red_right(llrb_node* n)
{
    n->color = LLRB_BLACK;
    n->right->color = LLRB_RED;

    if(llrb_tree_is_red(n->left->left)) {
        n = llrb_tree_rotate_right(n);
        n->color = LLRB_RED;
        n->left->color = LLRB_BLACK;
    } else {
        n->left->color = LLRB_RED;
    }

    return n;
}

static inline llrb_node* llrb_tree_get_min(llrb_node* n)
{
    if(!n->left) {
        return n;
    } else {
        return llrb_tree_get_min(n->left);
    }
}

static inline llrb_node* llrb_tree_erase_min(llrb_node* n, llrb_node** detached)
{
    // 가장 작은 노드는 해제하지 않고 떼어 내기만 함
    // the smallest node is only detached, not freed
    if(!n->left) {
        *detached = n;

        return NULL;
    }

    // 내려가는 길에 빨간 노드가 없으면 빨간 노드를 왼쪽으로 옮김
    // if there are no red nodes on the way down, move a red node to the left
    if(!llrb_tree_is_red(n->left) && !llrb_tree_is_red(n->left->left)) {
        n = llrb_tree_move_red_left(n);
    }

    n->left = llrb_tree_erase_min(n->left, detached);

    return llrb_tree_adjust(n);
}

static inline llrb_node* llrb_tree_erase_node(const llrb_tree* t, llrb_node* n, const void* key,
        llrb_node** removed)
{
    if(t->compare(key, llrb_tree_data(t, n)) < 0) {
        if(!n->left) {
            return n;
        }

        // 내려가는 길에 빨간 노드가 없으면 빨간 노드를 왼쪽으로 옮김
        // if there are no red nodes on the way down, move a red node to the left
        if(!llrb_tree_is_red(n->left) && !llrb_tree_is_red(n->left->left)) {
            n = llrb_tree_move_red_left(n);
        }

        n->left = llrb_tree_erase_node(t, n->left, key, removed);
    } else {
        // 내려가는 길에 왼쪽에 빨간 노드가 있으면 오른쪽으로 옮김
        // if there is a red node on the left while going down, move it to the right
        if(llrb_tree_is_red(n->left)) {
            n = llrb_tree_lean_right(n);
        }

        if(!n->right) {
            // 대상이 리프 노드인 경우
            // if the target is a leaf node

            /* 왼쪽에 빨간 노드가 있는 경우는 위에서 처리함.
               왼쪽에 검은 노드만 있는 경우는 없음 */
            /* the case where a red node is on the left was handled above.
               there is no case where only a black node is on the left */
            if(t->compare(key, llrb_tree_data(t, n)) == 0) {
                *removed = n;

                return NULL;
            } else {
                return n;
            }
        }

        // 내려가는 길에 빨간 노드가 없으면 빨간 노드를 오른쪽으로 옮김
        // if there are no red nodes on the way down, move a red node to the right
        if(!llrb_tree_is_red(n->right) && !llrb_tree_is_red(n->right->left)) {
            n = llrb_tree_move_red_right(n);
        }

        // 대상이 리프 노드가 아닌 경우
        // if the target is not a leaf node,
        if(t->compare(key, llrb_tree_data(t, n)) == 0) {
            llrb_node* successor;

            n->right = llrb_tree_erase_min(n->right, &successor);

            successor->left = n->left;
            successor->right = n->right;
            successor->color = n->color;

            *removed = n;

            n = successor;
        } else {
            n->right = llrb_tree_erase_node(t, n->right, key, removed);
        }
    }

    return llrb_tree_adjust(n);
}

static inline llrb_node* llrb_tree_get_max(llrb_node* n)
{
    if(!n->right) {
        return n;
    } else {
        return llrb_tree_get_max(n->right);
    }
}

static inline void llrb_tree_push_left(llrb_iter* i, llrb_node* n)
{
    for(; n; n = n->left) {
        i->stack[i->depth++] = n;
    }
}

static inline void llrb_tree_push_right(llrb_iter* i, llrb_node* n)
{
    for(; n; n = n->right) {
        i->stack[i->depth++] = n;
    }
}

static inline llrb_node* llrb_tree_seek(const llrb_tree* t, const void* key, int direction,
        llrb_iter* i)
{
    llrb_node* n = t ? t->root : NULL;

    if(i) {
        i->depth = 0;
        i->direction = direction;
    }

    while(n) {
        int order = t->compare(key, llrb_tree_data(t, n));

        if(order == 0) {
            if(i) {
                i->stack[i->depth++] = n;
            }

            return n;
        }

        // 진행 방향으로 대상 다음에 오는 조상만 보관
        // keep only the ancestors that come after the target in the traversal direction
        if(i && (order < 0) == (direction == LLRB_FORWARD)) {
            i->stack[i->depth++] = n;
        }

        n = order < 0 ? n->left : n->right;
    }

    if(i) {
        i->depth = 0;
    }

    return NULL;
}

static inline llrb_node* llrb_tree_peek(const llrb_iter* i)
{
    llrb_node* n = i->stack[i->depth - 1];

    if(i->direction == LLRB_FORWARD) {
        if(n->right) {
            return llrb_tree_get_min(n->right);
        }
    } else if(n->left) {
        return llrb_tree_get_max(n->left);
    }

    return i->depth > 1 ? i->stack[i->depth - 2] : NULL;
}
#ifdef __cplusplus
}
#endif
#endif

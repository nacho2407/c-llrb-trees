#ifndef LLRB_TREE_H
#define LLRB_TREE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* llrb_node color */
#define LLRB_RED 1
#define LLRB_BLACK 0

// 반복자 스택의 크기. size_t가 64비트 이하인 시스템 가정
#define LLRB_ITER_STACK_SIZE 128

#if SIZE_MAX > 0xFFFFFFFFFFFFFFFF
#error "LLRB_ITER_STACK_SIZE assumes that size_t is at most 64 bits wide"
#endif

/* llrb_iter direction */
#define LLRB_FORWARD 1
#define LLRB_REVERSE 0

#define LLRB_ENOMEM (-1) // 메모리 할당 실패
#define LLRB_EINVAL (-2) // 잘못된 인자

typedef struct llrb_node
{
    int color;

    struct llrb_node* left;
    struct llrb_node* right;
} llrb_node;

typedef struct llrb_tree
{
    llrb_node* root;

    size_t size;

    int (*compare)(const void*, const void*);

    // 노드 안에서 데이터의 위치
    size_t offset;
} llrb_tree;

// 트리를 수정하면 erase에 넘긴 반복자를 뺀 모든 반복자 무효
typedef struct llrb_iter
{
    llrb_node* stack[LLRB_ITER_STACK_SIZE];

    size_t depth;

    int direction;
} llrb_iter;

// 미리 정의된 타입의 기본 비교 함수. set과 map의 DEFINE이나 init에 넘길 수 있음
int llrb_compare_i(const void* a, const void* b);
int llrb_compare_u(const void* a, const void* b);
int llrb_compare_ll(const void* a, const void* b);
int llrb_compare_f(const void* a, const void* b);
int llrb_compare_d(const void* a, const void* b);
int llrb_compare_c(const void* a, const void* b);
int llrb_compare_s(const void* a, const void* b);
int llrb_compare_v(const void* a, const void* b);

// set과 map이 쓰는 타입 무관 공통 함수
static inline void llrb_tree_init(llrb_tree* t, int (*compare)(const void*, const void*),
        size_t offset);
static inline int llrb_tree_insert(llrb_tree* t, const void* data,
        llrb_node* (*create)(const void*));
static inline llrb_node* llrb_tree_remove(llrb_tree* t, const void* key);
static inline llrb_node* llrb_tree_erase(llrb_tree* t, llrb_iter* i);
static inline llrb_node* llrb_tree_detach(llrb_tree* t);
static inline llrb_node* llrb_tree_find(const llrb_tree* t, const void* key, llrb_iter* i);
static inline llrb_node* llrb_tree_min(const llrb_tree* t);
static inline llrb_node* llrb_tree_max(const llrb_tree* t);
static inline llrb_node* llrb_tree_begin(const llrb_tree* t, llrb_iter* i);
static inline llrb_node* llrb_tree_rbegin(const llrb_tree* t, llrb_iter* i);
static inline llrb_node* llrb_tree_current(const llrb_iter* i);
static inline llrb_node* llrb_tree_next(llrb_iter* i);

static inline const void* llrb_tree_data(const llrb_tree* t, const llrb_node* n);
static inline int llrb_tree_is_red(const llrb_node* n);
static inline llrb_node* llrb_tree_rotate_left(llrb_node* n);
static inline void llrb_tree_change_color(llrb_node* first, llrb_node* second);
static inline llrb_node* llrb_tree_lean_left(llrb_node* n);
static inline llrb_node* llrb_tree_rotate_right(llrb_node* n);
static inline llrb_node* llrb_tree_lean_right(llrb_node* n);
static inline llrb_node* llrb_tree_flip_color(llrb_node* n);
static inline llrb_node* llrb_tree_adjust(llrb_node* n);
static inline llrb_node* llrb_tree_insert_node(const llrb_tree* t, llrb_node* n, const void* data,
        llrb_node* (*create)(const void*), int* result);
static inline llrb_node* llrb_tree_move_red_left(llrb_node* n);
static inline llrb_node* llrb_tree_move_red_right(llrb_node* n);
static inline llrb_node* llrb_tree_get_min(llrb_node* n);
static inline llrb_node* llrb_tree_erase_min(llrb_node* n, llrb_node** detached);
static inline llrb_node* llrb_tree_erase_node(const llrb_tree* t, llrb_node* n, const void* key,
        llrb_node** removed);
static inline llrb_node* llrb_tree_get_max(llrb_node* n);
static inline void llrb_tree_push_left(llrb_iter* i, llrb_node* n);
static inline void llrb_tree_push_right(llrb_iter* i, llrb_node* n);
static inline llrb_node* llrb_tree_seek(const llrb_tree* t, const void* key, int direction,
        llrb_iter* i);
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
    if(!n->left) {
        *detached = n;

        return NULL;
    }

    /* If there are no red nodes on the way down, move a red node to the left */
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

        /* If there are no red nodes on the way down, move a red node to the left */
        if(!llrb_tree_is_red(n->left) && !llrb_tree_is_red(n->left->left)) {
            n = llrb_tree_move_red_left(n);
        }

        n->left = llrb_tree_erase_node(t, n->left, key, removed);
    } else {
        /* If there is a red node on the left while going down, move it to the right */
        if(llrb_tree_is_red(n->left)) {
            n = llrb_tree_lean_right(n);
        }

        if(!n->right) {
            /* If the target is a leaf node,

               For your information, the case where a red node is on the left
               was handled above.
               There is no case where only a black node is on the left */
            if(t->compare(key, llrb_tree_data(t, n)) == 0) {
                *removed = n;

                return NULL;
            } else {
                return n;
            }
        }

        /* If there are no red nodes on the way down, move a red node to the right */
        if(!llrb_tree_is_red(n->right) && !llrb_tree_is_red(n->right->left)) {
            n = llrb_tree_move_red_right(n);
        }

        /* If the target is not a leaf node, */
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

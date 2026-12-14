#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "llrb/set.h"

/*!
 * \brief 2차원 좌표
 *        2D coordinate
 */
struct point
{
    int x;
    int y;
};

/*!
 * \brief 두 좌표를 x, y 순서로 비교한다
 *        compares two coordinates by x, then by y
 *
 * \param a 첫 번째 좌표(const struct point*)
 *          the first coordinate (const struct point*)
 * \param b 두 번째 좌표(const struct point*)
 *          the second coordinate (const struct point*)
 * \return a가 앞이면 음수, 같으면 0, 뒤면 양수
 *         A negative number if a comes first, 0 if they are equal,
 *         and a positive number if a comes later
 */
static int compare_point(const void* a, const void* b)
{
    const struct point* p = a;
    const struct point* q = b;

    if(p->x != q->x) {
        return (p->x > q->x) - (p->x < q->x);
    }

    return (p->y > q->y) - (p->y < q->y);
}

// struct point를 담는 set 타입과 함수. DECLARE는 헤더에 둘 수 있고, DEFINE은 소스 파일 하나에만 둠
// set type and functions holding struct point.
// DECLARE can go in a header, and DEFINE goes in only one source file
LLRB_SET_DECLARE(point, struct point)
LLRB_SET_DEFINE(point, struct point, compare_point)

/*!
 * \brief 두 int를 내림차순으로 비교한다
 *        compares two integers in descending order
 *
 * \param a 첫 번째 값(const int*)
 *          the first value (const int*)
 * \param b 두 번째 값(const int*)
 *          the second value (const int*)
 * \return a가 b보다 크면 음수, 같으면 0, 작으면 양수
 *         A negative number if a is greater than b, 0 if they are equal,
 *         and a positive number if a is less than b
 */
static int compare_descending(const void* a, const void* b)
{
    int x = *(const int*) a;
    int y = *(const int*) b;

    return (x < y) - (x > y);
}

/*!
 * \brief set이 가진 문자열을 해제한다
 *        frees a string owned by the set
 *
 * \param data 해제할 원소의 주소(char**)
 *             the address of the element to free (char**)
 */
static void free_string(void* data)
{
    free(*(char**) data);
}

/*!
 * \brief 미리 정의된 int set으로 삽입, 검색, 삭제, 순회
 *        insertion, search, removal, and traversal with the predefined int set
 */
static void basic_usage(void)
{
    printf("== basic usage ==\n");

    llrb_set_i s;

    // 비교 함수와 해제 함수가 NULL이면 기본 비교 함수(오름차순) 사용, 원소 해제 없음
    // if the compare and deallocation functions are NULL,
    // the default compare function (ascending order) is used and elements are not freed
    if(llrb_set_init_i(&s, NULL, NULL) != 0) {
        return;
    }

    int keys[] = {50, 20, 80, 20, 10, 70};

    for(size_t k = 0; k < sizeof(keys) / sizeof(keys[0]); k++) {
        // 새로 넣으면 1, 이미 있으면 0, 할당 실패면 LLRB_ENOMEM, 잘못된 인자면 LLRB_EINVAL
        // 1 if newly inserted, 0 if already present, LLRB_ENOMEM if allocation fails,
        // and LLRB_EINVAL if an argument is invalid
        int result = llrb_set_insert_i(&s, keys[k]);

        if(result < 0) {
            fprintf(stderr, "insert failed: %d\n", result);
            break;
        }

        printf("insert %d -> %d\n", keys[k], result);
    }

    // 빈 set이면 min과 max는 NULL 반환
    // min and max return NULL for an empty set
    printf("size %zu, min %d, max %d\n", llrb_set_size_i(&s), *llrb_set_min_i(&s),
            *llrb_set_max_i(&s));
    printf("contains 70 -> %d\n", llrb_set_contains_i(&s, 70));
    printf("contains 60 -> %d\n", llrb_set_contains_i(&s, 60));

    // 지우면 1, 없으면 0
    // 1 if removed, and 0 if not found
    printf("remove 20 -> %d\n", llrb_set_remove_i(&s, 20));
    printf("remove 60 -> %d\n", llrb_set_remove_i(&s, 60));

    llrb_set_iter_i it;
    const int* p;

    // p는 원소를 가리키는 읽기 전용 포인터
    // p is a read-only pointer to the element
    printf("forward:");
    llrb_set_foreach(i, &s, &it, p) {
        printf(" %d", *p);
    }
    printf("\n");

    printf("reverse:");
    llrb_set_foreach_reverse(i, &s, &it, p) {
        printf(" %d", *p);
    }
    printf("\n");

    // 모든 노드 해제
    // free all nodes
    llrb_set_destroy_i(&s);
}

/*!
 * \brief 찾은 원소부터 순회하고, 순회 중에 원소를 지운다
 *        traverses from a found element and removes elements during the traversal
 */
static void iterator_usage(void)
{
    printf("\n== iterator usage ==\n");

    llrb_set_i s;

    if(llrb_set_init_i(&s, NULL, NULL) != 0) {
        return;
    }

    for(int k = 1; k <= 10; k++) {
        if(llrb_set_insert_i(&s, k) < 0) {
            llrb_set_destroy_i(&s);
            return;
        }
    }

    llrb_set_iter_i it;
    const int* p;

    // find에 반복자를 넘기면 찾은 원소부터 next로 이어서 순회 가능
    // passing an iterator to find lets next continue the traversal from the found element
    printf("from 7:");
    for(p = llrb_set_find_i(&s, 7, &it); p; p = llrb_set_next_i(&it)) {
        printf(" %d", *p);
    }
    printf("\n");

    // 순회 중 삭제는 erase로. erase는 넘긴 반복자를 다음 원소로 옮기고, 다른 반복자는 무효
    // use erase to remove during a traversal.
    // erase moves the given iterator to the next element and invalidates other iterators
    p = llrb_set_begin_i(&s, &it);

    while(p) {
        if(*p % 2 == 0) {
            llrb_set_erase_i(&s, &it);
            p = llrb_set_current_i(&it);
        } else {
            p = llrb_set_next_i(&it);
        }
    }

    printf("odd only:");
    llrb_set_foreach(i, &s, &it, p) {
        printf(" %d", *p);
    }
    printf("\n");

    llrb_set_destroy_i(&s);
}

/*!
 * \brief 미리 정의된 타입에 다른 비교 함수를 쓴다
 *        uses a different compare function with a predefined type
 */
static void custom_compare(void)
{
    printf("\n== custom compare ==\n");

    llrb_set_i s;

    // init에 준 비교 함수가 기본 비교 함수보다 우선
    // the compare function given to init takes precedence over the default compare function
    if(llrb_set_init_i(&s, compare_descending, NULL) != 0) {
        return;
    }

    for(int k = 1; k <= 5; k++) {
        if(llrb_set_insert_i(&s, k) < 0) {
            llrb_set_destroy_i(&s);
            return;
        }
    }

    llrb_set_iter_i it;
    const int* p;

    printf("descending:");
    llrb_set_foreach(i, &s, &it, p) {
        printf(" %d", *p);
    }
    printf("\n");

    llrb_set_destroy_i(&s);
}

/*!
 * \brief 직접 정의한 struct point set을 쓴다
 *        uses a set of the user-defined struct point
 */
static void custom_type(void)
{
    printf("\n== custom type ==\n");

    llrb_set_point s;

    // DEFINE에 기본 비교 함수 compare_point를 줬으므로 NULL이면 compare_point 사용
    // since compare_point was given to DEFINE as the default compare function,
    // NULL uses compare_point
    if(llrb_set_init_point(&s, NULL, NULL) != 0) {
        return;
    }

    struct point points[] = {{2, 1}, {1, 5}, {1, 2}, {2, 1}};

    for(size_t k = 0; k < sizeof(points) / sizeof(points[0]); k++) {
        printf("insert (%d, %d) -> %d\n", points[k].x, points[k].y,
                llrb_set_insert_point(&s, points[k]));
    }

    printf("contains (1, 5) -> %d\n", llrb_set_contains_point(&s, (struct point) {1, 5}));

    llrb_set_iter_point it;
    const struct point* p;

    printf("points:");
    llrb_set_foreach(point, &s, &it, p) {
        printf(" (%d, %d)", p->x, p->y);
    }
    printf("\n");

    llrb_set_destroy_point(&s);
}

/*!
 * \brief 동적 할당한 문자열을 set이 소유하게 한다
 *        lets the set own dynamically allocated strings
 */
static void owned_strings(void)
{
    printf("\n== owned strings ==\n");

    llrb_set_s words;

    // 해제 함수는 remove, erase, clear, destroy가 원소를 버릴 때마다 원소의 주소로 호출
    // the deallocation function is called with the address of the element
    // whenever remove, erase, clear, or destroy discard an element
    if(llrb_set_init_s(&words, NULL, free_string) != 0) {
        return;
    }

    const char* source[] = {"pear", "apple", "fig", "apple"};

    for(size_t k = 0; k < sizeof(source) / sizeof(source[0]); k++) {
        char* copy = strdup(source[k]);

        if(!copy) {
            break;
        }

        // 1이 아니면(중복, 할당 실패) set이 소유하지 않으므로 직접 해제
        // if not 1 (duplicate or allocation failure), the set does not own it, so free it directly
        if(llrb_set_insert_s(&words, copy) != 1) {
            free(copy);
        }
    }

    llrb_set_iter_s it;
    char* const* p;

    // 문자열 set의 기본 비교 함수는 strcmp
    // the default compare function of the string set is strcmp
    printf("words:");
    llrb_set_foreach(s, &words, &it, p) {
        printf(" %s", *p);
    }
    printf("\n");

    // 검색과 삭제의 키는 내용만 같으면 충분. 지운 원소는 free_string으로 해제
    // keys for search and removal only need equal contents.
    // removed elements are freed with free_string
    printf("remove fig -> %d\n", llrb_set_remove_s(&words, "fig"));
    printf("size %zu\n", llrb_set_size_s(&words));

    llrb_set_destroy_s(&words);
}

int main(void)
{
    basic_usage();
    iterator_usage();
    custom_compare();
    custom_type();
    owned_strings();

    return 0;
}

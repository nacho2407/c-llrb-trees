#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "llrb/map.h"

// map은 미리 정의된 타입이 없으므로 DECLARE와 DEFINE으로 직접 만듦
// DECLARE는 헤더에 둘 수 있고, DEFINE은 소스 파일 하나에만 두어야 함
// map has no predefined types, so create them with DECLARE and DEFINE
// DECLARE can go in a header, but DEFINE must go in only one source file

// 키가 int, 값이 double인 map. 기본 비교 함수 llrb_compare_i 사용
// map with int keys and double values. uses the default compare function llrb_compare_i
LLRB_MAP_DECLARE(id, int, double)
LLRB_MAP_DEFINE(id, int, double, llrb_compare_i)

// 키가 문자열, 값이 int인 map. llrb_compare_s는 strcmp
// map with string keys and int values. llrb_compare_s is strcmp
LLRB_MAP_DECLARE(si, char*, int)
LLRB_MAP_DEFINE(si, char*, int, llrb_compare_s)

/*!
 * \brief map이 가진 문자열 키를 해제한다
 *        frees a string key owned by the map
 *
 * \param key 해제할 키의 주소(char**)
 *            the address of the key to free (char**)
 */
static void free_key(void* key)
{
    free(*(char**) key);
}

/*!
 * \brief 삽입, 값 읽기와 바꾸기, 삭제, 순회
 *        insertion, reading and changing values, removal, and traversal
 */
static void basic_usage(void)
{
    printf("== basic usage ==\n");

    llrb_map_id m;

    // 비교 함수가 NULL이면 DEFINE에 준 비교 함수 사용. 해제 함수가 NULL이면 키와 값 해제 없음
    // if the compare function is NULL, the one given to DEFINE is used.
    // if the deallocation functions are NULL, keys and values are not freed
    if(llrb_map_init_id(&m, NULL, NULL, NULL) != 0) {
        return;
    }

    // 새로 넣으면 1, 이미 있는 키면 값을 바꾸지 않고 0, 할당 실패면 LLRB_ENOMEM
    // 1 if newly inserted, 0 without changing the value if the key already exists,
    // and LLRB_ENOMEM if allocation fails
    printf("insert 3 -> %d\n", llrb_map_insert_id(&m, 3, 0.3));
    printf("insert 1 -> %d\n", llrb_map_insert_id(&m, 1, 0.1));
    printf("insert 2 -> %d\n", llrb_map_insert_id(&m, 2, 0.2));
    printf("insert 3 -> %d\n", llrb_map_insert_id(&m, 3, 9.9));

    // get은 값의 포인터를 돌려줌. 없는 키면 NULL 반환
    // get returns a pointer to the value. returns NULL for a missing key
    double* value = llrb_map_get_id(&m, 3);

    *value += 1.0;
    printf("get 3 -> %.1f\n", *value);
    printf("get 4 -> %s\n", llrb_map_get_id(&m, 4) ? "found" : "NULL");

    // 원소의 주소는 그 원소를 지우기 전까지 그대로이므로, 다른 키를 지운 뒤에도 value 사용 가능
    // an element's address stays the same until that element is removed,
    // so value is still usable after removing other keys
    printf("remove 2 -> %d\n", llrb_map_remove_id(&m, 2));
    printf("value of 3 -> %.1f\n", *value);

    llrb_map_iter_id it;
    llrb_map_entry_id* p;

    // p->key와 p->value로 원소를 읽음. **키 변경은 정상 동작을 보장하지 않음**
    // read the element through p->key and p->value.
    // **changing the key does not guarantee correct behavior**
    printf("entries:");
    llrb_map_foreach(id, &m, &it, p) {
        printf(" (%d, %.1f)", p->key, p->value);
    }
    printf("\n");

    // 빈 map이면 min과 max는 NULL 반환
    // min and max return NULL for an empty map
    printf("size %zu, min key %d, max key %d\n", llrb_map_size_id(&m), llrb_map_min_id(&m)->key,
            llrb_map_max_id(&m)->key);

    llrb_map_destroy_id(&m);
}

/*!
 * \brief 찾은 원소부터 순회하고, 순회 중에 원소를 지운다
 *        traverses from a found element and removes elements during the traversal
 */
static void iterator_usage(void)
{
    printf("\n== iterator usage ==\n");

    llrb_map_id m;

    if(llrb_map_init_id(&m, NULL, NULL, NULL) != 0) {
        return;
    }

    for(int k = 1; k <= 8; k++) {
        if(llrb_map_insert_id(&m, k, k * 0.5) < 0) {
            llrb_map_destroy_id(&m);
            return;
        }
    }

    llrb_map_iter_id it;
    llrb_map_entry_id* p;

    // find에 반복자를 넘기면 찾은 원소부터 next로 이어서 순회 가능
    // passing an iterator to find lets next continue the traversal from the found element
    printf("from 5:");
    for(p = llrb_map_find_id(&m, 5, &it); p; p = llrb_map_next_id(&it)) {
        printf(" %d", p->key);
    }
    printf("\n");

    // 순회 중 삭제는 erase로. erase는 넘긴 반복자를 다음 원소로 옮기고, 다른 반복자는 무효
    // use erase to remove during a traversal.
    // erase moves the given iterator to the next element and invalidates other iterators
    p = llrb_map_begin_id(&m, &it);

    while(p) {
        if(p->value < 2.0) {
            llrb_map_erase_id(&m, &it);
            p = llrb_map_current_id(&it);
        } else {
            p = llrb_map_next_id(&it);
        }
    }

    printf("value >= 2.0, reverse:");
    llrb_map_foreach_reverse(id, &m, &it, p) {
        printf(" (%d, %.1f)", p->key, p->value);
    }
    printf("\n");

    llrb_map_destroy_id(&m);
}

/*!
 * \brief 동적 할당한 문자열 키로 단어 수를 센다
 *        counts words with dynamically allocated string keys
 */
static void word_count(void)
{
    printf("\n== word count ==\n");

    llrb_map_si counts;

    // 해제 함수는 remove, erase, clear, destroy가 원소를 버릴 때마다 키와 값의 주소로 호출
    // the deallocation functions are called with the addresses of the keys and values
    // whenever remove, erase, clear, or destroy discard an element
    if(llrb_map_init_si(&counts, NULL, free_key, NULL) != 0) {
        return;
    }

    char text[] = "the quick brown fox jumps over the lazy dog the end";

    for(char* word = strtok(text, " "); word; word = strtok(NULL, " ")) {
        int* count = llrb_map_get_si(&counts, word);

        if(count) {
            ++*count;
            continue;
        }

        char* key = strdup(word);

        if(!key) {
            break;
        }

        // 1이 아니면(할당 실패) map이 키를 소유하지 않으므로 직접 해제
        // if not 1 (allocation failure), the map does not own the key, so free it directly
        if(llrb_map_insert_si(&counts, key, 1) != 1) {
            free(key);
        }
    }

    llrb_map_iter_si it;
    llrb_map_entry_si* p;

    printf("counts:");
    llrb_map_foreach(si, &counts, &it, p) {
        printf(" %s=%d", p->key, p->value);
    }
    printf("\n");

    // 검색과 삭제의 키는 내용만 같으면 충분. 지운 키는 free_key로 해제
    // keys for search and removal only need equal contents. removed keys are freed with free_key
    printf("contains fox -> %d\n", llrb_map_contains_si(&counts, "fox"));
    printf("remove the -> %d\n", llrb_map_remove_si(&counts, "the"));
    printf("size %zu\n", llrb_map_size_si(&counts));

    llrb_map_destroy_si(&counts);
}

int main(void)
{
    basic_usage();
    iterator_usage();
    word_count();

    return 0;
}

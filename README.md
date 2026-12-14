# 🌳 c-llrb-trees

**한국어** | [English](./README_en.md)

***C로 구현한 좌편향 레드-블랙 트리 기반 set과 map***

2024.07. ~ 2024.08., 2026.11. ~ 2026.12.

Robert Sedgewick의 좌편향 레드-블랙 트리(Left-Leaning Red-Black Tree, LLRB Tree)를 C로 구현하고, 그 위에 원소 타입마다 매크로로 만들어 쓰는 set과 map을 만들었습니다.


## 🎮 프로젝트 소개

- **LLRB 트리를 직접 구현한 프로젝트**입니다. Left-Leaning Red-Black Trees(Robert Sedgewick, 2008)의 Java 코드를 바탕으로 C로 구현했습니다

- set과 map은 원소 타입마다 매크로로 만들어 사용합니다. `DECLARE` 매크로가 타입과 함수를 선언하고 `DEFINE` 매크로가 함수를 정의하며, `int`, `char*` 등 8가지 기본 자료형 set을 미리 제공합니다

- **트리 핵심 코드는 타입과 무관한 공통 코드로 분리**되어 있습니다. set과 map은 공통 코드 위에서 동작합니다


## ✨ 구현 결과

- **set**

  원소를 넣고(`insert`), 지우고(`remove`), 찾고(`find`, `contains`), 가장 작거나 큰 원소를 구할(`min`, `max`) 수 있습니다. `int`, `unsigned int`, `long long int`, `float`, `double`, `char`, `char*`, `void*`의 set은 `llrb_set_i`, `llrb_set_s` 등의 이름으로 미리 제공합니다

- **map**

  키와 값을 함께 담고, `get`으로 값의 포인터를 얻어 값을 읽거나 바꿀 수 있습니다. 이미 있는 키를 넣으면 값을 덮어쓰지 않고 0을 반환합니다. 기본 제공 비교 함수(`llrb_compare_i` 등)나 사용자 정의 비교 함수와 함께 `LLRB_MAP_DEFINE`에 넘겨 정의합니다

- **비교 함수**

  `qsort` 스타일 3방향 비교 함수를 사용합니다. `init`에 비교 함수를 넘기면 `DEFINE`에 준 기본 비교 함수보다 우선 사용됩니다

- **반복자**

  정순(`llrb_set_foreach`)과 역순(`llrb_set_foreach_reverse`)으로 순회할 수 있고, `find`에 반복자를 넘기면 찾은 원소부터 이어서 순회합니다. 순회 중에는 `erase`로 현재 원소를 지우고 다음 원소로 넘어갈 수 있습니다. map도 같은 형태의 함수와 매크로를 사용합니다

- **원소 소유권**

  `init`에 해제 함수를 넘기면 `remove`, `erase`, `clear`, `destroy`가 원소(map은 키와 값)를 버릴 때마다 해당 주소로 해제 함수를 호출합니다. 원소의 주소는 그 원소를 지우기 전까지 바뀌지 않으므로 map의 `get`이 돌려준 포인터는 다른 키를 지운 뒤에도 유효합니다

- **오류 처리**

  결과는 반환값으로 알립니다. 할당에 실패하면 `LLRB_ENOMEM`, 인자가 잘못되면 `LLRB_EINVAL`을 반환하고, 라이브러리가 직접 출력하거나 전역 상태를 사용하지 않습니다

- **C++ 호환**

  공개 헤더를 C++ 코드에서도 그대로 포함하여 사용할 수 있습니다

- **성능**

  로컬 벤치마크를 통해 원소 1,000,000개의 `int` set을 glibc `tsearch`, C++ STL `std::set`과 비교했습니다. 표는 원소 하나당 소요된 시간을 나타낸 것으로, 값이 낮을수록 빠릅니다

  | 연산 | `llrb_set` | `tsearch` | `std::set` |
  |------|------------:|-----------:|------------:|
  | 무작위 순서 삽입 | 702.0 | 484.4 | 492.4 |
  | 오름차순 삽입 | 182.4 | 159.3 | 151.6 |
  | 있는 키 검색 | 623.0 | 433.5 | 310.7 |
  | 없는 키 검색 | 732.5 | 555.7 | 314.7 |
  | 순회 | 28.1 | 41.9 | 102.1 |
  | 무작위 순서 삭제 | 941.1 | 496.6 | 676.1 |

  *표 1. 5번 측정한 값의 중앙값. 측정 단위: 나노초. 측정 환경: AMD Ryzen 7 5700X, Debian(WSL2), clang 23.1.8(`-O2`), glibc 2.41, libstdc++(GCC 14)*

  순회는 셋 중 **가장 빠르고**, 나머지 연산은 가장 빠른 쪽보다 1.2 ~ 2.3배 느립니다


## 🧑‍💻 작업 상세

### LLRB 트리 구현

- **목표**

  논문의 LLRB 트리를 C로 구현하면서, set과 map이 함께 사용하는 삽입과 삭제를 구현합니다

- **구현 내용**

  삽입은 재귀에서 돌아 올라오면서 4-node를 바로 나누는 2-3 트리 버전입니다. 논문의 삽입 코드에서 색 뒤집기를 재귀 호출 뒤로 옮긴 형태로, 연산을 마친 트리는 언제나 2-3 트리에 대응합니다

  삭제는 논문의 2-3 트리용 하향식 삭제를 따릅니다

    - **없는 키와 마지막 원소의 삭제**: 논문 코드는 없는 키를 지우거나 마지막 남은 원소를 지울 때 null을 참조해 멈춥니다. 이 구현은 두 경우를 모두 처리합니다

    - **노드 바꿔 끼우기**: 자식이 둘인 노드를 지울 때 논문은 오른쪽 서브트리의 가장 작은 키를 복사해 오지만, 이 구현은 그 노드를 떼어 내 지울 노드의 자리에 끼웁니다. 원소의 주소가 그 원소를 지우기 전까지 바뀌지 않는 덕분에, map의 `get`이 반환한 값 포인터는 다른 키를 지워도 유효합니다

- **관련 코드**

  [`include/llrb/tree.h`](./include/llrb/tree.h)


### set과 map의 공통 구조

- **목표**

  set과 map이 트리 코드를 각자 두지 않고, 원소 타입과 무관한 하나의 트리 코드를 함께 사용하도록 설계합니다

- **구현 내용**

  색과 두 자식만 담은 공통 노드 `llrb_node`를 set과 map 노드의 맨 앞에 두어, 공통 코드는 모든 노드를 `llrb_node`로 다룹니다. 원소를 비교할 때는 노드 시작 주소에 원소까지의 거리(오프셋)를 더해 원소의 주소를 구하고, 이를 비교 함수에 넘깁니다. set과 map의 매크로는 원소 타입에 맞는 노드 생성과 해제, 공개 함수만 정의하고, 삽입, 삭제, 탐색, 순회는 공통 코드에 맡깁니다

  map의 원소 구조체 `llrb_map_entry_<이름>`은 `key`를 맨 앞에 두어 set과 같은 비교 함수를 키에 그대로 사용하고, 탐색 함수는 이 구조체의 포인터를 반환합니다

- **관련 코드**

  [`include/llrb/tree.h`](./include/llrb/tree.h), [`include/llrb/set.h`](./include/llrb/set.h), [`include/llrb/map.h`](./include/llrb/map.h)


### API 설계

- **목표**

  set과 map이 같은 규칙으로 동작하고, C 라이브러리로 쓰기 편한 API를 만듭니다

- **구현 내용**

  set과 map의 함수는 `llrb_set_<동작>_<이름>`, `llrb_map_<동작>_<이름>`의 동일한 이름 규칙과 동일한 반환값 규칙을 따릅니다. 비교 함수는 `qsort` 스타일 3방향 비교 함수이고, `DEFINE`에 기본 비교 함수를 주거나 `init`에서 바꿀 수 있습니다. 결과는 출력이나 전역 상태 대신 반환값으로 알립니다

  `init`과 `destroy`는 호출한 쪽이 가진 구조체를 초기화하고 정리만 하며, 원소의 해제는 `init`에 넘긴 해제 함수에 위임합니다. map은 키와 값의 해제 함수를 따로 받습니다

  노드에 부모 포인터가 없으므로 반복자는 방문할 노드를 스택에 쌓아 순회합니다. 스택은 동적 할당 없이 반복자 구조체 안의 128칸 배열로 두었고, 이는 `size_t`가 64비트 이하인 환경을 가정한 크기입니다. `erase`는 지운 원소의 다음 원소로 반복자를 옮겨, 순회 중에도 원소를 지울 수 있게 합니다

- **관련 코드**

  [`include/llrb/set.h`](./include/llrb/set.h), [`include/llrb/map.h`](./include/llrb/map.h)


## 🛠️ 기술 스택

- **Language**: C99

- **Build**: CMake


## 🖥️ 구조

```mermaid
flowchart TD
    type[원소 타입] --> macro[DECLARE와 DEFINE 매크로]
    compare[비교 함수] --> macro
    macro --> set[set]
    macro --> map[map]
    set --> core[공통 트리 코드]
    map --> core
    core --> update[삽입과 삭제]
    core --> search[탐색과 순회]
    update --> node[공통 노드 llrb_node]
    search --> node
```


## 📁 디렉토리 구조

```
c-llrb-trees/
├── examples/       // set과 map 사용 예시
├── include/
│   └── llrb/
│       ├── map.h   // map
│       ├── set.h   // set
│       └── tree.h  // 공통 트리 코드와 기본 비교 함수
├── src/            // 미리 만든 set과 기본 비교 함수의 정의
└── CMakeLists.txt  // 빌드 설정
```


## ❓ 빌드 및 실행

### 소스 빌드

- 요구 사항

    - C99를 지원하는 C 컴파일러

    - CMake 3.21 이상

1. 저장소 루트에서 `cmake -S . -B build`로 구성

2. `cmake --build build`로 빌드

3. 빌드 폴더의 `examples/` 아래에 생긴 `set_example`, `map_example` 실행

- 참고

    - 예시는 이 프로젝트를 최상위 프로젝트로 빌드할 때만 함께 빌드되며, `-DLLRB_BUILD_EXAMPLES=OFF` 옵션으로 라이브러리만 빌드할 수 있습니다

    - 기본은 정적 라이브러리이고, `-DBUILD_SHARED_LIBS=ON` 옵션을 통해 공유 라이브러리로 빌드할 수 있습니다

    - `cmake --install build`로 라이브러리와 `include/llrb/`의 헤더를 설치합니다


### 사용

다른 CMake 프로젝트에서는 이 저장소를 하위 폴더로 넣고 `llrb::llrb`에 링크합니다.

```cmake
add_subdirectory(c-llrb-trees)
target_link_libraries(<타겟 이름> PRIVATE llrb::llrb)
```

미리 제공하는 기본 자료형 set은 헤더만 포함하여 바로 사용할 수 있고, 다른 타입은 `DECLARE`와 `DEFINE` 매크로로 선언 / 정의합니다. `DECLARE`는 헤더에 두어도 되지만, `DEFINE`은 소스 파일 하나에만 둡니다.

```c
#include <stdio.h>

#include "llrb/map.h"
#include "llrb/set.h"

// 키가 문자열, 값이 int인 map
LLRB_MAP_DECLARE(si, char*, int)
LLRB_MAP_DEFINE(si, char*, int, llrb_compare_s)

int main(void)
{
    llrb_set_i s;
    llrb_set_iter_i it;
    const int* p;

    llrb_set_init_i(&s, NULL, NULL);
    llrb_set_insert_i(&s, 3);
    llrb_set_insert_i(&s, 1);
    llrb_set_insert_i(&s, 2);

    // 1, 2, 3 순서로 방문
    llrb_set_foreach(i, &s, &it, p) {
        printf("%d\n", *p);
    }

    llrb_set_destroy_i(&s);

    llrb_map_si m;

    llrb_map_init_si(&m, NULL, NULL, NULL);
    llrb_map_insert_si(&m, "hina", 3);
    llrb_map_insert_si(&m, "apple", 5);
    printf("apple: %d\n", *llrb_map_get_si(&m, "apple"));
    llrb_map_destroy_si(&m);

    return 0;
}
```

더 많은 사용법은 [`examples/`](./examples)를 참고해 주세요.


## 📚 참고 자료

- 자료구조(2023-1), 국립금오공과대학교 컴퓨터소프트웨어공학과

- Robert Sedgewick, [Left-Leaning Red-Black Trees](https://sedgewick.io/wp-content/themes/sedgewick/papers/2008LLRB.pdf), 2008


## ⚖️ 라이선스

이 프로젝트의 코드는 MIT 라이선스로 공개합니다. 자세한 내용은 [LICENSE](./LICENSE)를 확인해 주세요.

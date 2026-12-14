# 🌳 c-llrb-trees

[한국어](./README.md) | **English**

***A set and map built on left-leaning red-black trees in C***

2024.07. ~ 2024.08., 2026.11. ~ 2026.12.

This project implements Robert Sedgewick's left-leaning red-black tree(LLRB tree) in C, and builds on it a set and a map that are generated with macros for each element type.


## 🎮 Project Overview

- This project is a **hands-on implementation of the LLRB tree**. It is written in C based on the Java code in Left-Leaning Red-Black Trees(Robert Sedgewick, 2008)

- Sets and maps are generated with macros for each element type. The `DECLARE` macro declares the types and functions, the `DEFINE` macro defines the functions, and sets for 8 basic types such as `int` and `char*` are provided out of the box

- **The core tree code is separated into type-independent common code**. Both the set and the map run on top of this common code


## ✨ Features

- **Set**

  Elements can be inserted(`insert`), removed(`remove`), and looked up(`find`, `contains`), and the smallest or largest element can be retrieved(`min`, `max`). Sets of `int`, `unsigned int`, `long long int`, `float`, `double`, `char`, `char*`, and `void*` are provided under names such as `llrb_set_i` and `llrb_set_s`

- **Map**

  A map stores keys together with values, and `get` returns a pointer to a value so that the value can be read or changed. Inserting a key that already exists returns 0 without overwriting the value. A map is defined by passing a built-in compare function(such as `llrb_compare_i`) or a user-defined one to `LLRB_MAP_DEFINE`

- **Compare Functions**

  `qsort`-style three-way compare functions are used. A compare function passed to `init` takes precedence over the default compare function given to `DEFINE`

- **Iterators**

  Elements can be traversed in order(`llrb_set_foreach`) and in reverse(`llrb_set_foreach_reverse`), and passing an iterator to `find` continues the traversal from the found element. During traversal, `erase` removes the current element and moves on to the next one. The map uses functions and macros of the same form

- **Element Ownership**

  If a free function is passed to `init`, `remove`, `erase`, `clear`, and `destroy` call it with the element's address whenever they discard an element(the key and the value for a map). An element's address does not change until that element is removed, so a pointer returned by the map's `get` stays valid even after other keys are removed

- **Error Handling**

  Results are reported through return values. Functions return `LLRB_ENOMEM` when allocation fails and `LLRB_EINVAL` when an argument is invalid, and the library never prints output or uses global state

- **C++ Compatibility**

  The public headers can be included and used as-is from C++ code

- **Performance**

  A local benchmark compared an `int` set of 1,000,000 elements with glibc `tsearch` and the C++ STL `std::set`. The table shows the time taken per element, and lower is faster

  | Operation | `llrb_set` | `tsearch` | `std::set` |
  |------|------------:|-----------:|------------:|
  | Insert in random order | 702.0 | 484.4 | 492.4 |
  | Insert in ascending order | 182.4 | 159.3 | 151.6 |
  | Find an existing key | 623.0 | 433.5 | 310.7 |
  | Find a missing key | 732.5 | 555.7 | 314.7 |
  | Iterate | 28.1 | 41.9 | 102.1 |
  | Remove in random order | 941.1 | 496.6 | 676.1 |

  *Table 1. Median of 5 runs. Unit: nanoseconds. Environment: AMD Ryzen 7 5700X, Debian(WSL2), clang 23.1.8(`-O2`), glibc 2.41, libstdc++(GCC 14)*

  Iteration is **the fastest** of the three, and the other operations are 1.2 ~ 2.3 times slower than the fastest one


## 🧑‍💻 Work Details

### LLRB Tree Implementation

- **Goal**

  Implement the paper's LLRB tree in C, including the insertion and deletion shared by the set and the map

- **Implementation**

  Insertion is the 2-3 tree variant, which splits 4-nodes right away on the way back up from the recursion. It moves the color flip in the paper's insertion code after the recursive calls, so the tree always corresponds to a 2-3 tree once an operation finishes

  Deletion follows the paper's top-down deletion for 2-3 trees

    - **Deleting absent keys and the last element**: The paper's code dereferences null and crashes when deleting a key that does not exist or the last remaining element. This implementation handles both cases

    - **Swapping nodes**: When deleting a node with two children, the paper copies the smallest key of the right subtree, but this implementation detaches that node and puts it in place of the deleted node. Because an element's address does not change until that element is removed, a value pointer returned by the map's `get` stays valid even when other keys are removed

- **Related Code**

  [`include/llrb/tree.h`](./include/llrb/tree.h)


### Shared Structure of the Set and Map

- **Goal**

  Design the set and the map to share a single type-independent tree implementation instead of each keeping its own tree code

- **Implementation**

  The common node `llrb_node`, which holds only the color and the two children, is placed at the start of every set and map node, so the common code treats every node as an `llrb_node`. To compare elements, it adds the distance to the element(the offset) to the node's start address to get the element's address, and passes that address to the compare function. The set and map macros define only node creation and release for the element type and the public functions, and leave insertion, deletion, search, and traversal to the common code

  The map's element struct `llrb_map_entry_<name>` places `key` first so that the same compare functions as the set apply to keys as-is, and the lookup functions return pointers to this struct

- **Related Code**

  [`include/llrb/tree.h`](./include/llrb/tree.h), [`include/llrb/set.h`](./include/llrb/set.h), [`include/llrb/map.h`](./include/llrb/map.h)


### API Design

- **Goal**

  Build an API in which the set and the map follow the same rules and that is convenient to use as a C library

- **Implementation**

  Set and map functions follow the same naming rule, `llrb_set_<operation>_<name>` and `llrb_map_<operation>_<name>`, and the same return value rules. Compare functions are `qsort`-style three-way compare functions, and a default one can be given to `DEFINE` and replaced in `init`. Results are reported through return values instead of output or global state

  `init` and `destroy` only initialize and clean up a struct owned by the caller, and releasing elements is delegated to the free function passed to `init`. The map takes separate free functions for keys and values

  Because nodes have no parent pointers, iterators traverse the tree by pushing the nodes to visit onto a stack. The stack is a 128-slot array inside the iterator struct with no dynamic allocation, a size that assumes `size_t` is at most 64 bits. `erase` moves the iterator to the element after the removed one, so elements can be removed during traversal

- **Related Code**

  [`include/llrb/set.h`](./include/llrb/set.h), [`include/llrb/map.h`](./include/llrb/map.h)


## 🛠️ Tech Stack

- **Language**: C99

- **Build**: CMake


## 🖥️ Architecture

```mermaid
flowchart TD
    type[Element type] --> macro[DECLARE and DEFINE macros]
    compare[Compare function] --> macro
    macro --> set[Set]
    macro --> map[Map]
    set --> core[Common tree code]
    map --> core
    core --> update[Insertion and deletion]
    core --> search[Search and traversal]
    update --> node[Common node llrb_node]
    search --> node
```


## 📁 Directory Structure

```
c-llrb-trees/
├── examples/       // Set and map usage examples
├── include/
│   └── llrb/
│       ├── map.h   // Map
│       ├── set.h   // Set
│       └── tree.h  // Common tree code and default compare functions
├── src/            // Definitions of the predefined sets and default compare functions
└── CMakeLists.txt  // Build configuration
```


## ❓ Build and Run

### Building from Source

- Requirements

    - A C compiler that supports C99

    - CMake 3.21 or later

1. Configure with `cmake -S . -B build` from the repository root

2. Build with `cmake --build build`

3. Run `set_example` and `map_example`, created under `examples/` in the build folder

- Notes

    - The examples are built only when this project is built as the top-level project, and the library alone can be built with the `-DLLRB_BUILD_EXAMPLES=OFF` option

    - The library is static by default, and it can be built as a shared library with the `-DBUILD_SHARED_LIBS=ON` option

    - `cmake --install build` installs the library and the headers in `include/llrb/`


### Usage

In another CMake project, add this repository as a subdirectory and link to `llrb::llrb`.

```cmake
add_subdirectory(c-llrb-trees)
target_link_libraries(<target name> PRIVATE llrb::llrb)
```

The predefined sets for basic types can be used right away by including the header, and other types are declared / defined with the `DECLARE` and `DEFINE` macros. `DECLARE` can go in a header, but `DEFINE` must go in only one source file.

```c
#include <stdio.h>

#include "llrb/map.h"
#include "llrb/set.h"

// map with string keys and int values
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

    // visits 1, 2, 3 in order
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

See [`examples/`](./examples) for more usage.


## 📚 References

- Data Structures(Spring 2023), Department of Computer Software Engineering, Kumoh National Institute of Technology

- Robert Sedgewick, [Left-Leaning Red-Black Trees](https://sedgewick.io/wp-content/themes/sedgewick/papers/2008LLRB.pdf), 2008


## ⚖️ License

This project's code is released under the MIT License. See [LICENSE](./LICENSE) for details.

cmake_minimum_required(VERSION 3.16)

project(DataStructuresCPP VERSION 1.0.0 LANGUAGES CXX)

# Use C++17 without compiler-specific extensions.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compile only non-template implementation files.
add_library(dscpp STATIC
    src/sstring.cpp
    src/hstring.cpp
    src/istring.cpp
    src/huffman_tree.cpp
)
add_library(dscpp::dscpp ALIAS dscpp)

target_include_directories(dscpp PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_compile_features(dscpp PUBLIC cxx_std_17)

# Template implementations in src/ are included by their headers.
# Do not compile them as independent library sources.
if(MSVC)
    target_compile_options(dscpp PRIVATE /W4)
else()
    target_compile_options(dscpp PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Optional standalone smoke check; no test source is committed.
set(_dscpp_default_checks OFF)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(_dscpp_default_checks ON)
endif()
option(DSCPP_BUILD_CHECKS "Build basic data structure checks" ${_dscpp_default_checks})
if(DSCPP_BUILD_CHECKS)
    enable_testing()
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/dscpp_check.cpp" [=[
#include "sequential_list.h"
#include "singly_linked_list.h"
#include "circular_linked_list.h"
#include "doubly_linked_list.h"
#include "doubly_circular_linked_list.h"
#include "stack.h"
#include "queue.h"
#include "sstring.h"
#include "hstring.h"
#include "istring.h"
#include "sequential_binary_tree.h"
#include "binary_tree.h"
#include "triple_binary_tree.h"
#include "parent_binary_tree.h"
#include "threaded_binary_tree.h"
#include "parent_tree.h"
#include "child_tree.h"
#include "variable_child_tree.h"
#include "child_list_tree.h"
#include "parent_child_tree.h"
#include "child_sibling_tree.h"
#include "forest.h"
#include "huffman_tree.h"

#include "array.h"
#include "symmetric_matrix.h"
#include "triangular_matrix.h"
#include "diagonal_matrix.h"
#include "triple_sparse_matrix.h"
#include "row_logical_sparse_matrix.h"
#include "row_linked_sparse_matrix.h"
#include "cross_list_sparse_matrix.h"

// Return a failure code even in Release builds.
int main() {
    using namespace dscpp;
    SequentialList<int> m0;
    SinglyLinkedList<int> m1;
    CircularLinkedList<int> m2;
    DoublyLinkedList<int> m3;
    DoublyCircularLinkedList<int> m4;
    Stack<int> m5;
    Queue<int> m6;
    SString m7;
    HString m8;
    LString m9;
    SqBiTree<int> m10;
    BiTree<int> m11;
    TriTree<int> m12;
    BPTree<int> m13;
    BiThrTree<int> m14;
    PTree<int> m15;
    ChildTree<int> m16;
    VariableChildTree<int> m17;
    CTree<int> m18;
    ParentChildTree<int> m19;
    CSTree<int> m20;
    Forest<int> m21;
    HuffmanTree m22;
    if (!m0.ListInsert(1, 42)) return 1;
    if (!m1.ListInsert(1, 42)) return 2;
    if (!m2.ListInsert(1, 42)) return 3;
    if (!m3.ListInsert(1, 42)) return 4;
    if (!m4.ListInsert(1, 42)) return 5;
    int value = 0;
    if (!m5.Push(42) || !m5.Pop(value) || value != 42) return 6;
    if (!m6.Enqueue(42) || !m6.Dequeue(value) || value != 42) return 7;
    if (!m7.StrAssign("abc") || m7.StrLength() != 3) return 8;
    if (!m8.StrAssign("abc") || m8.StrLength() != 3) return 9;
    if (!m9.StrAssign("abc") || m9.StrLength() != 3) return 10;
    const int values[] = {1, 2, 0, 0, 3, 0, 0};
    const bool present[] = {true, true, false, false, true, false, false};
    if (!m10.CreateBiTree(values, present, 7) || m10.BiTreeDepth() != 2) return 11;
    if (!m11.CreateBiTree(values, present, 7) || m11.BiTreeDepth() != 2) return 12;
    if (!m12.CreateBiTree(values, present, 7) || m12.BiTreeDepth() != 2) return 13;
    if (!m13.CreateBiTree(values, present, 7) || m13.BiTreeDepth() != 2) return 14;
    if (!m14.CreateBiTree(values, present, 7) || m14.BiTreeDepth() != 2) return 15;
    const int nodes[] = {1, 2, 3};
    const int parents[] = {-1, 0, 0};
    if (!m15.CreateTree(nodes, parents, 3) || m15.TreeDepth() != 2) return 16;
    if (!m16.CreateTree(nodes, parents, 3) || m16.TreeDepth() != 2) return 17;
    if (!m17.CreateTree(nodes, parents, 3) || m17.TreeDepth() != 2) return 18;
    if (!m18.CreateTree(nodes, parents, 3) || m18.TreeDepth() != 2) return 19;
    if (!m19.CreateTree(nodes, parents, 3) || m19.TreeDepth() != 2) return 20;
    if (!m20.CreateTree(nodes, parents, 3) || m20.TreeDepth() != 2) return 21;
    if (!m21.CreateForest(nodes, parents, 3) || m21.TreeCount() != 1) return 22;
    if (!m21.ForestToBiTree(m11)) return 23;
    const long long weights[] = {7, 5, 2, 4};
    long long wpl = 0;
    if (!m22.CreateHuffmanTree(weights, 4) || !m22.WPL(wpl) || wpl != 35) return 24;
    Array<int> a;
    if (!a.InitArray({2, 3}) || !a.Assign(42, {1, 2}) || !a.Value(value, {1, 2}) || value != 42) return 25;
    SymmetricMatrix<int> sym;
    if (!sym.InitMatrix(3) || !sym.Assign(2, 0, 42) || !sym.Value(0, 2, value) || value != 42) return 26;
    TriangularMatrix<int> tri;
    if (!tri.InitMatrix(3, false, 7) || !tri.Value(2, 0, value) || value != 7) return 27;
    DiagonalMatrix<int> diag;
    if (!diag.InitMatrix(3, 1) || diag.StorageSize() != 7 || !diag.Assign(1, 2, 42) || !diag.Value(1, 2, value) || value != 42) return 28;
    const Triple<int> entries[] = {{1, 2, 7}, {2, 1, 3}};
    TSMatrix<int> s29, t29;
    if (!s29.CreateSMatrix(2, 3, entries, 2) || !t29.TransposeSMatrix(s29) || !t29.Value(2, 1, value) || value != 7) return 29;
    RLSMatrix<int> s30, t30;
    if (!s30.CreateSMatrix(2, 3, entries, 2) || !t30.TransposeSMatrix(s30) || !t30.Value(2, 1, value) || value != 7) return 30;
    RowLinkedMatrix<int> s31, t31;
    if (!s31.CreateSMatrix(2, 3, entries, 2) || !t31.TransposeSMatrix(s31) || !t31.Value(2, 1, value) || value != 7) return 31;
    CrossList<int> s32, t32;
    if (!s32.CreateSMatrix(2, 3, entries, 2) || !t32.TransposeSMatrix(s32) || !t32.Value(2, 1, value) || value != 7) return 32;
    return 0;
}
]=])
    add_executable(dscpp_check "${CMAKE_CURRENT_BINARY_DIR}/dscpp_check.cpp")
    target_link_libraries(dscpp_check PRIVATE dscpp::dscpp)
    if(MSVC)
        target_compile_options(dscpp_check PRIVATE /W4)
    else()
        target_compile_options(dscpp_check PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME data_structures_check COMMAND dscpp_check)
endif()

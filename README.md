# Data Structures CPP

> Data structure implementations written in C++17.

本项目用于记录数据结构课程的学习过程，并将常见数据结构整理为可复用的 C++17 实现。采用结构体描述存储结构、类封装操作，提供中英双语注释，并使用 CMake 管理构建。

## 已实现模块 / Implementations

目前包含 31 个模块，包括线性表、栈与队列、串、数组与矩阵、树与森林。

| Category / 类别 | Class / 类 | Description / 说明 |
|---|---|---|
| Linear List / 线性表 | [`SequentialList<T>`](include/sequential_list.h) | 顺序表 |
| Linked List / 链表 | [`SinglyLinkedList<T>`](include/singly_linked_list.h) | 单链表 |
| Linked List / 链表 | [`CircularLinkedList<T>`](include/circular_linked_list.h) | 循环单链表 |
| Linked List / 链表 | [`DoublyLinkedList<T>`](include/doubly_linked_list.h) | 双链表 |
| Linked List / 链表 | [`DoublyCircularLinkedList<T>`](include/doubly_circular_linked_list.h) | 双向循环链表 |
| Stack / 栈 | [`Stack<T>`](include/stack.h) | 固定容量顺序栈 |
| Queue / 队列 | [`Queue<T>`](include/queue.h) | 动态循环队列 |
| String / 串 | [`SString`](include/sstring.h) | 定长顺序串 |
| String / 串 | [`HString`](include/hstring.h) | 堆分配串 |
| String / 串 | [`LString`](include/istring.h) | 块链串（文件名 istring） |
| Array / 数组 | [`Array<T>`](include/array.h) | 多维数组（行优先与列优先） |
| Matrix / 特殊矩阵 | [`SymmetricMatrix<T>`](include/symmetric_matrix.h) | 对称矩阵压缩存储 |
| Matrix / 特殊矩阵 | [`TriangularMatrix<T>`](include/triangular_matrix.h) | 上、下三角矩阵压缩存储 |
| Matrix / 特殊矩阵 | [`DiagonalMatrix<T>`](include/diagonal_matrix.h) | 可配置半带宽的对角矩阵 |
| Sparse Matrix / 稀疏矩阵 | [`TSMatrix<T>`](include/triple_sparse_matrix.h) | 三元组顺序表 |
| Sparse Matrix / 稀疏矩阵 | [`RLSMatrix<T>`](include/row_logical_sparse_matrix.h) | 行逻辑链接顺序表 |
| Sparse Matrix / 稀疏矩阵 | [`RowLinkedMatrix<T>`](include/row_linked_sparse_matrix.h) | 带行指针的单链表 |
| Sparse Matrix / 稀疏矩阵 | [`CrossList<T>`](include/cross_list_sparse_matrix.h) | 十字链表 |
| Binary Tree / 二叉树 | [`SqBiTree<T>`](include/sequential_binary_tree.h) | 顺序存储 |
| Binary Tree / 二叉树 | [`BiTree<T>`](include/binary_tree.h) | 二叉链表 |
| Binary Tree / 二叉树 | [`TriTree<T>`](include/triple_binary_tree.h) | 三叉链表 |
| Binary Tree / 二叉树 | [`BPTree<T>`](include/parent_binary_tree.h) | 双亲表示 |
| Binary Tree / 二叉树 | [`BiThrTree<T>`](include/threaded_binary_tree.h) | 线索链表 |
| Tree / 树 | [`PTree<T>`](include/parent_tree.h) | 双亲表示 |
| Tree / 树 | [`ChildTree<T>`](include/child_tree.h) | 同构多重孩子链表 |
| Tree / 树 | [`VariableChildTree<T>`](include/variable_child_tree.h) | 不同构多重孩子链表 |
| Tree / 树 | [`CTree<T>`](include/child_list_tree.h) | 孩子链表 |
| Tree / 树 | [`ParentChildTree<T>`](include/parent_child_tree.h) | 带双亲的孩子链表 |
| Tree / 树 | [`CSTree<T>`](include/child_sibling_tree.h) | 孩子兄弟表示 |
| Forest / 森林 | [`Forest<T>`](include/forest.h) | 森林及二叉树转换 |
| Huffman Tree / 哈夫曼树 | [`HuffmanTree`](include/huffman_tree.h) | 哈夫曼编码及 WPL |

## 项目结构 / Structure

```text
Data-Structures-CPP/
├── include/
│   ├── array.h
│   ├── binary_tree.h
│   ├── child_list_tree.h
│   ├── child_sibling_tree.h
│   ├── child_tree.h
│   ├── circular_linked_list.h
│   ├── cross_list_sparse_matrix.h
│   ├── diagonal_matrix.h
│   ├── doubly_circular_linked_list.h
│   ├── doubly_linked_list.h
│   ├── forest.h
│   ├── hstring.h
│   ├── huffman_tree.h
│   ├── istring.h
│   ├── parent_binary_tree.h
│   ├── parent_child_tree.h
│   ├── parent_tree.h
│   ├── queue.h
│   ├── row_linked_sparse_matrix.h
│   ├── row_logical_sparse_matrix.h
│   ├── sequential_binary_tree.h
│   ├── sequential_list.h
│   ├── singly_linked_list.h
│   ├── sstring.h
│   ├── stack.h
│   ├── symmetric_matrix.h
│   ├── threaded_binary_tree.h
│   ├── triangular_matrix.h
│   ├── triple_binary_tree.h
│   ├── triple_sparse_matrix.h
│   └── variable_child_tree.h
├── src/
│   ├── array.cpp
│   ├── binary_tree.cpp
│   ├── child_list_tree.cpp
│   ├── child_sibling_tree.cpp
│   ├── child_tree.cpp
│   ├── circular_linked_list.cpp
│   ├── cross_list_sparse_matrix.cpp
│   ├── diagonal_matrix.cpp
│   ├── doubly_circular_linked_list.cpp
│   ├── doubly_linked_list.cpp
│   ├── forest.cpp
│   ├── hstring.cpp
│   ├── huffman_tree.cpp
│   ├── istring.cpp
│   ├── parent_binary_tree.cpp
│   ├── parent_child_tree.cpp
│   ├── parent_tree.cpp
│   ├── queue.cpp
│   ├── row_linked_sparse_matrix.cpp
│   ├── row_logical_sparse_matrix.cpp
│   ├── sequential_binary_tree.cpp
│   ├── sequential_list.cpp
│   ├── singly_linked_list.cpp
│   ├── sstring.cpp
│   ├── stack.cpp
│   ├── symmetric_matrix.cpp
│   ├── threaded_binary_tree.cpp
│   ├── triangular_matrix.cpp
│   ├── triple_binary_tree.cpp
│   ├── triple_sparse_matrix.cpp
│   └── variable_child_tree.cpp
├── CMakeLists.txt
├── .gitignore
├── LICENSE
└── README.md
```

`build/` 为本地生成目录，不纳入源码管理。

## 构建 / Build

需要 C++17 编译器和 CMake 3.16 或更新版本。

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

使用 VS Code CMake Tools 时，可依次执行 `CMake: Configure`、`CMake: Build`、`CMake: Run Tests`。如旧缓存配置冲突，可先执行 `CMake: Delete Cache and Reconfigure`。

项目生成静态库 `dscpp`（MSVC 通常为 `dscpp.lib`，MinGW/GCC 通常为 `libdscpp.a`）。独立构建默认启用基本检查程序，检查源码在构建目录自动生成，不新增 tests/ 或 examples/ 目录。使用 `-DDSCPP_BUILD_CHECKS=OFF` 可关闭检查。基础检查不等于完整单元测试。

## 使用 / Usage

```cmake
add_subdirectory(path/to/Data-Structures-CPP)
add_executable(example main.cpp)
target_link_libraries(example PRIVATE dscpp::dscpp)
```

```cpp
#include <iostream>
#include "binary_tree.h"
#include "huffman_tree.h"

bool Visit(const char& value) {
    std::cout << value << ' ';
    return true;
}

int main() {
    dscpp::BiTree<char> tree;
    const char values[] = {'A', 'B', ' ', ' ', 'C', ' ', ' '};
    const bool present[] = {true, true, false, false, true, false, false};

    if (!tree.CreateBiTree(values, present, 7)) {
        return 1;
    }

    tree.PreOrderTraverse(Visit); // A B C
    std::cout << '\n';

    dscpp::HuffmanTree huffman;
    const long long weights[] = {7, 5, 2, 4};
    long long wpl = 0;
    if (!huffman.CreateHuffmanTree(weights, 4) || !huffman.WPL(wpl)) {
        return 1;
    }
    std::cout << wpl << '\n'; // 35
    return 0;
}
```

## 实现约定 / Implementation Notes

- 所有模块位于 `dscpp` 命名空间。
- 线性表、栈、队列、数组、矩阵、普通树、二叉树和森林为类模板；头文件引入对应的 `.cpp` 模板定义，使用时需保留 `include/` 和 `src/` 相对目录关系。
- `SString`、`HString`、`LString` 和 `HuffmanTree` 为非模板类，由静态库单独编译实现文件。块链串实际类名为 `LString`，现有仓库文件名为 `istring.h` 和 `istring.cpp`。
- 线性表及串的位置通常从 1 开始；普通树、二叉树结点编号从 0 开始，`-1` 表示空结点；哈夫曼树采用从 1 开始的编号，0 表示空结点。具体以头文件为准。
- 树与森林当前使用固定容量约定；顺序二叉树还受数组位置映射限制。修改树结构后，必要时重新获取结点编号。
- 不依赖 Vehicle、BankCustomer 等习题专用业务类型。

## 数组与矩阵 / Arrays and Matrices

- `Array<T>` 支持 1–8 维、行优先及列优先存储，数组及特殊矩阵下标从 0 开始。
- `SymmetricMatrix<T>`、`TriangularMatrix<T>`、`DiagonalMatrix<T>` 分别实现对称、三角及带状对角矩阵的压缩存储。三角矩阵的非存储区域共享常数，对角矩阵带外元素为零。
- 四种稀疏矩阵采用从 1 开始的行列下标，`T{}` 表示零值。三元组和行逻辑链接实现普通及快速转置，四种结构均支持加减乘、转置、复制、输出和元素赋值。
- 稀疏矩阵运算要求元素支持相等比较及对应算术操作；使用数值类型时，调用者应保证算术结果可表示。三元组原地移动要求元素复制赋值不抛出异常。
- 数组和矩阵的所有权不可通过默认复制构造或赋值转移；稀疏矩阵提供 `CopySMatrix()` 显式复制。

```cpp
#include "array.h"
#include "triple_sparse_matrix.h"

int main() {
    dscpp::Array<int> a;
    if (!a.InitArray({2, 3}) || !a.Assign(42, {1, 2})) return 1;
    dscpp::TSMatrix<int> m, t;
    const dscpp::Triple<int> entries[] = {{1, 2, 7}};
    if (!m.CreateSMatrix(2, 3, entries, 1) || !t.FastTransposeSMatrix(m)) return 2;
    int value = 0;
    return t.Value(2, 1, value) && value == 7 ? 0 : 3;
}
```

## 参考资料 / References

- 严蔚敏、吴伟民：《数据结构（C语言版）》
- 程杰：《大话数据结构》
- Robert Sedgewick, Kevin Wayne: *Algorithms*, 4th Edition
- 原继东：数据结构课程课件，北京交通大学

## License

GNU Affero General Public License v3.0 only (`AGPL-3.0-only`). See [LICENSE](LICENSE).

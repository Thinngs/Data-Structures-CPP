// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_THREADED_BINARY_TREE_H
#define DSCPP_THREADED_BINARY_TREE_H

#include <memory>
#include <utility>

namespace dscpp {

// C = 100 为本模块容量；结点位序从 0 开始，-1 表示空。
// C = 100 is the capacity; node indices are 0-based, and -1 means absent.

// 结点结构 / Node structure.
template <typename T>
struct BiThrTreeNode {
    T data{};
    int id = -1;
    BiThrTreeNode<T>* lchild = nullptr;
    BiThrTreeNode<T>* rchild = nullptr;
    bool LTag = false;
    bool RTag = false;
};

// 存储结构 / Storage structure.
template <typename T>
struct BiThrTreeData {
    std::unique_ptr<BiThrTreeNode<T>> nodes[100];
    int root = -1;
    BiThrTreeNode<T> head;
    int order = -1;
};

template <typename T>
class BiThrTree {
private:
    std::unique_ptr<BiThrTreeData<T>> tree = std::make_unique<BiThrTreeData<T>>();

    // 检查结点 / Validate node. Time: O(1).
    bool Valid(int e) const noexcept;
    // 转换结点指针 / Convert node pointer. Time: O(1).
    int Id(const BiThrTreeNode<T>* p) const noexcept;
    // 连接孩子 / Attach child. Time: O(1).
    void Link(int e, int side, int c);
    // 清除线索 / Remove threads. Time: O(C).
    void Unthread() noexcept;
    // 建立单个结点的线索 / Thread one node. Time: O(1).
    void MarkThread(int e, int& pre);
    // 按指定顺序线索化 / Thread in the selected order. Time: O(n).
    void Thread(int e, int& pre, int order);
    // 初始化头结点与线索 / Initialize header and threads. Time: O(C).
    void BuildThreads(int order);
    // 求后序首结点 / Find first postorder node. Time: O(h).
    int FirstPost(int e) const noexcept;
    // 分配结点 / Allocate a node. Time: O(C).
    int Allocate(int parent, int side, const T& value);
    // 复制子树 / Clone a subtree. Time: O(nC).
    bool Clone(const BiThrTree& source, int e, int parent, int side, const BiThrTree* extra = nullptr, int target = -1, int branch = 0);
    // 读取扩展先序 / Read extended preorder. Time: O(nC).
    bool Build(const T* values, const bool* present, int count, int& k, int parent, int side);
    // 删除子树 / Remove subtree. Time: O(n).
    void Remove(int e);
    // 求深度 / Compute depth. Time: O(n).
    int Depth(int e) const;
    // 递归遍历 / Recursive traversal. Time: O(n).
    bool Walk(int e, bool (*visit)(const T&), int order) const;
    // 交换存储所有权 / Swap storage ownership. Time: O(1).
    void Adopt(BiThrTree& other) noexcept;
    // 禁止浅拷贝 / Disable shallow copying.
    BiThrTree(const BiThrTree&) = delete;
    BiThrTree& operator=(const BiThrTree&) = delete;

public:
    // 创建空树 / Create empty tree. Time: O(C).
    BiThrTree();

    // 初始化 / Initialize tree. Time: O(C).
    void InitBiTree();

    // 清空树 / Clear tree. Time: O(C).
    void ClearBiTree();

    // 销毁树 / Destroy tree. Time: O(C).
    void DestroyBiTree();

    // 判空 / Check empty. Time: O(1).
    bool BiTreeEmpty() const noexcept;

    // 求根 / Get root. Time: O(1).
    int Root() const noexcept;

    // 取值 / Read value. Time: O(1).
    bool Value(int e, T& value) const;

    // 赋值 / Assign value. Time: O(1).
    bool Assign(int e, const T& value);

    // 求孩子 / Get child. Time: O(1).
    int LeftChild(int e) const noexcept;

    // 求孩子 / Get child. Time: O(1).
    int RightChild(int e) const noexcept;

    // 求双亲 / Get parent. Time: O(C).
    int Parent(int e) const noexcept;

    // 求兄弟 / Get sibling. Time: O(C).
    int LeftSibling(int e) const noexcept;

    // 求兄弟 / Get sibling. Time: O(C).
    int RightSibling(int e) const noexcept;

    // 求深度 / Get depth. Time: O(n).
    int BiTreeDepth() const;

    // 按扩展先序建树 / Build from extended preorder. Time: O(nC).
    bool CreateBiTree(const T* values, const bool* present, int count);

    // 插入子树，原子树接至新根右侧 / Insert subtree, attaching old subtree to its right. Time: O(nC).
    bool InsertChild(int e, int LR, const BiThrTree& c);

    // 删除子树 / Delete subtree. Time: O(n).
    bool DeleteChild(int e, int LR);

    // 递归遍历 / Recursive traversal. Time: O(n).
    bool PreOrderTraverse(bool (*visit)(const T&)) const;

    // 递归遍历 / Recursive traversal. Time: O(n).
    bool InOrderTraverse(bool (*visit)(const T&)) const;

    // 递归遍历 / Recursive traversal. Time: O(n).
    bool PostOrderTraverse(bool (*visit)(const T&)) const;

    // 层序遍历 / Level-order traversal. Time: O(n).
    bool LevelOrderTraverse(bool (*visit)(const T&)) const;

    // 非递归中序遍历 / Iterative inorder traversal. Time: O(n).
    bool InOrderTraverseNonRecursive(bool (*visit)(const T&)) const;

    // 中序线索化 / Build inorder threads. Time: O(C).
    void InOrderThreading();

    // 先序线索化 / Build preorder threads. Time: O(C).
    void PreOrderThreading();

    // 后序线索化 / Build postorder threads. Time: O(C).
    void PostOrderThreading();

    // 线索先序遍历 / Threaded preorder traversal. Time: O(n).
    bool PreOrderTraverse_Thr(bool (*visit)(const T&));

    // 线索后序遍历 / Threaded postorder traversal. Time: O(nC).
    bool PostOrderTraverse_Thr(bool (*visit)(const T&));

    // 线索中序遍历 / Threaded inorder traversal. Time: O(n).
    bool InOrderTraverse_Thr(bool (*visit)(const T&));

};

}  // namespace dscpp

// 模板定义必须可见 / Template definitions must be visible to callers.
#include "../src/threaded_binary_tree.cpp"

#endif  // DSCPP_THREADED_BINARY_TREE_H

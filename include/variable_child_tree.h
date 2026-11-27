// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_VARIABLE_CHILD_TREE_H
#define DSCPP_VARIABLE_CHILD_TREE_H

#include <memory>
#include <utility>

namespace dscpp {

// C = 100 为本模块容量；结点位序从 0 开始，-1 表示空。
// C = 100 is the capacity; node indices are 0-based, and -1 means absent.

// 树结点 / Tree node.
template <typename T>
struct VariableChildTreeNode {
    T data{};
    bool used = false;
    std::unique_ptr<VariableChildTreeNode<T>*[]> children;
    int degree = 0;
};

// 树存储结构 / Tree storage.
template <typename T>
struct VariableChildTreeData {
    VariableChildTreeNode<T> nodes[100]{};
    int root = -1;
    int n = 0;
};

template <typename T>
class VariableChildTree {
private:
    std::unique_ptr<VariableChildTreeData<T>> tree = std::make_unique<VariableChildTreeData<T>>();

    // 检查结点 / Validate node. Time: O(1).
    bool Valid(int e) const noexcept;
    // 获取结点下标 / Get node index. Time: O(1).
    int Id(const VariableChildTreeNode<T>* p) const noexcept;
    // 追加孩子 / Append child. Time: O(C).
    void Attach(int p, int c);
    // 获取第 i 个孩子 / Get ith child. Time: O(C).
    int ChildAt(int e, int i) const noexcept;
    // 分配新结点 / Allocate node. Time: O(C).
    int Allocate(int parent, const T& value);
    // 递归创建子树 / Build a subtree. Time: O(nC).
    bool Build(const T* values, const int* parents, int n, int e, int p);
    // 复制子树并执行插入或删除 / Clone with optional insertion or deletion. Time: O(nC).
    bool Clone(const VariableChildTree& source, int e, int p, int target = -1, int pos = 0, const VariableChildTree* extra = nullptr);
    // 求深度 / Compute depth. Time: O(nC).
    int Depth(int e) const;
    // 递归遍历 / Recursive traversal. Time: O(nC).
    bool Walk(int e, bool (*visit)(const T&), bool post) const;

public:
    VariableChildTree(const VariableChildTree&) = delete;
    VariableChildTree& operator=(const VariableChildTree&) = delete;

    // 创建空树 / Create empty tree. Time: O(C).
    VariableChildTree();

    // 初始化 / Initialize tree. Time: O(C).
    void InitTree();

    // 清空树 / Clear tree. Time: O(C).
    void ClearTree();

    // 销毁树 / Destroy tree. Time: O(C).
    void DestroyTree();

    // 判空 / Check empty. Time: O(1).
    bool TreeEmpty() const noexcept;

    // 求根 / Get root. Time: O(1).
    int Root() const noexcept;

    // 取值 / Read value. Time: O(1).
    bool Value(int e, T& value) const;

    // 赋值 / Assign value. Time: O(1).
    bool Assign(int e, const T& value);

    // 求双亲 / Get parent. Time: O(nC).
    int Parent(int e) const noexcept;

    // 最左孩子 / Get leftmost child. Time: O(C).
    int LeftChild(int e) const noexcept;

    // 右兄弟 / Get right sibling. Time: O(nC).
    int RightSibling(int e) const noexcept;

    // 求深度 / Get depth. Time: O(nC).
    int TreeDepth() const;

    // 由双亲定义建树 / Build from parent definition. Time: O(nC).
    bool CreateTree(const T* values, const int* parents, int n);

    // 插入第 i 棵子树 / Insert ith subtree. Time: O(nC).
    bool InsertChild(int p, int i, const VariableChildTree& c);

    // 删除第 i 棵子树 / Delete ith subtree. Time: O(nC).
    bool DeleteChild(int p, int i);

    // 先根遍历 / Preorder traversal. Time: O(nC).
    bool PreOrderTraverse(bool (*visit)(const T&)) const;

    // 后根遍历 / Postorder traversal. Time: O(nC).
    bool PostOrderTraverse(bool (*visit)(const T&)) const;

    // 遍历树（先根） / Traverse tree in preorder. Time: O(nC).
    bool TraverseTree(bool (*visit)(const T&)) const;

    // 层次遍历 / Level-order traversal. Time: O(nC).
    bool LevelOrderTraverse(bool (*visit)(const T&)) const;

};

}  // namespace dscpp

// 模板定义必须可见 / Template definitions must be visible to callers.
#include "../src/variable_child_tree.cpp"

#endif  // DSCPP_VARIABLE_CHILD_TREE_H

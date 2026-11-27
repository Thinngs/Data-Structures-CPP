// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_VARIABLE_CHILD_TREE_H_IMPL
#define DSCPP_VARIABLE_CHILD_TREE_H_IMPL

#include "../include/variable_child_tree.h"

namespace dscpp {

// 检查结点 / Validate node. Time: O(1).
template <typename T>
bool VariableChildTree<T>::Valid(int e) const noexcept {
    return e >= 0 && e < 100 && tree -> nodes[e].used;
}

// 获取结点下标 / Get node index. Time: O(1).
template <typename T>
int VariableChildTree<T>::Id(const VariableChildTreeNode<T>* p) const noexcept {
    return p ? static_cast<int>(p - tree -> nodes) : -1;
}

// 追加孩子 / Append child. Time: O(C).
template <typename T>
void VariableChildTree<T>::Attach(int p, int c) {
    auto& n = tree -> nodes[p];
    auto children = std::make_unique<VariableChildTreeNode<T>*[]>(n.degree + 1);
    for (int i = 0; i < n.degree; i ++) children[i] = n.children[i];
    children[n.degree ++] = &tree -> nodes[c];
    n.children = std::move(children);
}

// 获取第 i 个孩子 / Get ith child. Time: O(C).
template <typename T>
int VariableChildTree<T>::ChildAt(int e, int i) const noexcept {
    if (!Valid(e) || i < 1) return -1;
    auto& n = tree -> nodes[e];
    return i <= n.degree ? Id(n.children[i - 1]) : -1;
}

// 分配新结点 / Allocate node. Time: O(C).
template <typename T>
int VariableChildTree<T>::Allocate(int parent, const T& value) {
    if (tree -> n == 100) return -1;
    int i = tree -> n;
    tree -> nodes[i].data = value;
    tree -> nodes[i].used = true;
    tree -> n ++;
    if (parent == -1) tree -> root = i;
    else Attach(parent, i);
    return i;
}

// 递归创建子树 / Build a subtree. Time: O(nC).
template <typename T>
bool VariableChildTree<T>::Build(const T* values, const int* parents, int n, int e, int p) {
    int i = Allocate(p, values[e]);
    if (i == -1) return false;
    for (int j = 0; j < n; j ++) {
        if (parents[j] == e && !Build(values, parents, n, j, i)) return false;
    }
    return true;
}

// 复制子树并执行插入或删除 / Clone with optional insertion or deletion. Time: O(nC).
template <typename T>
bool VariableChildTree<T>::Clone(const VariableChildTree& source, int e, int p, int target, int pos, const VariableChildTree* extra) {
    int k = Allocate(p, source.tree -> nodes[e].data);
    if (k == -1) return false;
    int i = 1;
    for (;; i ++) {
        if (e == target && i == pos && extra && !Clone(*extra, extra -> Root(), k)) return false;
        int child = source.ChildAt(e, i);
        if (child == -1) break;
        if (e == target && i == pos && !extra) continue;
        if (!Clone(source, child, k, target, pos, extra)) return false;
    }
    return true;
}

// 求深度 / Compute depth. Time: O(nC).
template <typename T>
int VariableChildTree<T>::Depth(int e) const {
    if (!Valid(e)) return 0;
    int depth = 0;
    for (int i = 1, c; (c = ChildAt(e, i)) != -1; i ++) {
        int d = Depth(c);
        if (d > depth) depth = d;
    }
    return depth + 1;
}

// 递归遍历 / Recursive traversal. Time: O(nC).
template <typename T>
bool VariableChildTree<T>::Walk(int e, bool (*visit)(const T&), bool post) const {
    if (!Valid(e)) return true;
    if (!post && !visit(tree -> nodes[e].data)) return false;
    for (int i = 1, c; (c = ChildAt(e, i)) != -1; i ++) {
        if (!Walk(c, visit, post)) return false;
    }
    return !post || visit(tree -> nodes[e].data);
}

// 创建空树 / Create empty tree. Time: O(C).
template <typename T>
VariableChildTree<T>::VariableChildTree() {

}

// 初始化 / Initialize tree. Time: O(C).
template <typename T>
void VariableChildTree<T>::InitTree() {
    ClearTree();
}

// 清空树 / Clear tree. Time: O(C).
template <typename T>
void VariableChildTree<T>::ClearTree() {
    tree = std::make_unique<VariableChildTreeData<T>>();
}

// 销毁树 / Destroy tree. Time: O(C).
template <typename T>
void VariableChildTree<T>::DestroyTree() {
    ClearTree();
}

// 判空 / Check empty. Time: O(1).
template <typename T>
bool VariableChildTree<T>::TreeEmpty() const noexcept {
    return tree -> root == -1;
}

// 求根 / Get root. Time: O(1).
template <typename T>
int VariableChildTree<T>::Root() const noexcept {
    return tree -> root;
}

// 取值 / Read value. Time: O(1).
template <typename T>
bool VariableChildTree<T>::Value(int e, T& value) const {
    if (!Valid(e)) return false;
    value = tree -> nodes[e].data;
    return true;
}

// 赋值 / Assign value. Time: O(1).
template <typename T>
bool VariableChildTree<T>::Assign(int e, const T& value) {
    if (!Valid(e)) return false;
    tree -> nodes[e].data = value;
    return true;
}

// 求双亲 / Get parent. Time: O(nC).
template <typename T>
int VariableChildTree<T>::Parent(int e) const noexcept {
    if (!Valid(e)) return -1;
    for (int p = 0; p < tree -> n; p ++) {
        for (int i = 1, c; (c = ChildAt(p, i)) != -1; i ++) {
            if (c == e) return p;
        }
    }
    return -1;
}

// 最左孩子 / Get leftmost child. Time: O(C).
template <typename T>
int VariableChildTree<T>::LeftChild(int e) const noexcept {
    return ChildAt(e, 1);
}

// 右兄弟 / Get right sibling. Time: O(nC).
template <typename T>
int VariableChildTree<T>::RightSibling(int e) const noexcept {
    int p = Parent(e);
    if (p == -1) return -1;
    for (int i = 1, c; (c = ChildAt(p, i)) != -1; i ++) {
        if (c == e) return ChildAt(p, i + 1);
    }
    return -1;
}

// 求深度 / Get depth. Time: O(nC).
template <typename T>
int VariableChildTree<T>::TreeDepth() const {
    return Depth(Root());
}

// 由双亲定义建树 / Build from parent definition. Time: O(nC).
template <typename T>
bool VariableChildTree<T>::CreateTree(const T* values, const int* parents, int n) {
    if (n < 0 || n > 100 || (n && (!values || !parents))) return false;
    VariableChildTree result;
    if (n == 0) { tree.swap(result.tree); return true; }
    int root = -1;
    for (int i = 0; i < n; i ++) {
        if (parents[i] == -1) { if (root != -1) return false; root = i; }
        else if (parents[i] < 0 || parents[i] >= n || parents[i] == i) return false;
    }
    if (root == -1) return false;
    for (int i = 0; i < n; i ++) {
        int k = i, steps = 0;
        while (k != -1 && steps < n) { k = parents[k]; steps ++; }
        if (k != -1) return false;
    }
    if (!result.Build(values, parents, n, root, -1)) return false;
    tree.swap(result.tree);
    return true;
}

// 插入第 i 棵子树 / Insert ith subtree. Time: O(nC).
template <typename T>
bool VariableChildTree<T>::InsertChild(int p, int i, const VariableChildTree& c) {
    if (!Valid(p) || i < 1 || c.TreeEmpty() || tree -> n + c.tree -> n > 100) return false;
    if (i > 1 && ChildAt(p, i - 1) == -1) return false;
    VariableChildTree result;
    if (!result.Clone(*this, Root(), -1, p, i, &c)) return false;
    tree.swap(result.tree);
    return true;
}

// 删除第 i 棵子树 / Delete ith subtree. Time: O(nC).
template <typename T>
bool VariableChildTree<T>::DeleteChild(int p, int i) {
    if (ChildAt(p, i) == -1) return false;
    VariableChildTree result;
    if (!result.Clone(*this, Root(), -1, p, i)) return false;
    tree.swap(result.tree);
    return true;
}

// 先根遍历 / Preorder traversal. Time: O(nC).
template <typename T>
bool VariableChildTree<T>::PreOrderTraverse(bool (*visit)(const T&)) const {
    return visit && Walk(Root(), visit, false);
}

// 后根遍历 / Postorder traversal. Time: O(nC).
template <typename T>
bool VariableChildTree<T>::PostOrderTraverse(bool (*visit)(const T&)) const {
    return visit && Walk(Root(), visit, true);
}

// 遍历树（先根） / Traverse tree in preorder. Time: O(nC).
template <typename T>
bool VariableChildTree<T>::TraverseTree(bool (*visit)(const T&)) const {
    return PreOrderTraverse(visit);
}

// 层次遍历 / Level-order traversal. Time: O(nC).
template <typename T>
bool VariableChildTree<T>::LevelOrderTraverse(bool (*visit)(const T&)) const {
    if (!visit) return false;
    if (TreeEmpty()) return true;
    int q[100], front = 0, rear = 0;
    q[rear ++] = Root();
    while (front < rear) {
        int e = q[front ++];
        if (!visit(tree -> nodes[e].data)) return false;
        for (int i = 1, c; (c = ChildAt(e, i)) != -1; i ++) q[rear ++] = c;
    }
    return true;
}

}  // namespace dscpp

#endif  // DSCPP_VARIABLE_CHILD_TREE_H_IMPL

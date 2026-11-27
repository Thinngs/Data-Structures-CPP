// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_BINARY_TREE_H_IMPL
#define DSCPP_BINARY_TREE_H_IMPL

#include "../include/binary_tree.h"

namespace dscpp {

// 检查结点 / Validate node. Time: O(1).
template <typename T>
bool BiTree<T>::Valid(int e) const noexcept {
    return e >= 0 && e < 100 && tree -> nodes[e] != nullptr;
}

// 转换结点指针 / Convert node pointer. Time: O(1).
template <typename T>
int BiTree<T>::Id(const BiTreeNode<T>* p) const noexcept {
    return p ? p -> id : -1;
}

// 连接孩子 / Attach child. Time: O(1).
template <typename T>
void BiTree<T>::Link(int e, int side, int c) {
    if (side == 0) { tree -> nodes[e] -> lchild = c == -1 ? nullptr : tree -> nodes[c].get(); }
    else { tree -> nodes[e] -> rchild = c == -1 ? nullptr : tree -> nodes[c].get(); }
}

// 分配结点 / Allocate a node. Time: O(C).
template <typename T>
int BiTree<T>::Allocate(int parent, int side, const T& value) {
    int i = 0;
    while (i < 100 && Valid(i)) i ++;
    if (i == 100) return -1;
    auto node = std::make_unique<BiTreeNode<T>>();
    node -> data = value;
    node -> id = i;
    tree -> nodes[i] = std::move(node);
    if (parent == -1) tree -> root = i;
    else Link(parent, side, i);
    return i;
}

// 复制子树 / Clone a subtree. Time: O(nC).
template <typename T>
bool BiTree<T>::Clone(const BiTree& source, int e, int parent, int side, const BiTree* extra, int target, int branch) {
    if (extra && e == target && e != -1) {
        int i = Allocate(parent, side, source.tree -> nodes[e] -> data);
        if (i == -1) return false;
        int old = branch == 0 ? source.LeftChild(e) : source.RightChild(e);
        int other = branch == 0 ? source.RightChild(e) : source.LeftChild(e);
        int c = Allocate(i, branch, extra -> tree -> nodes[extra -> Root()] -> data);
        if (c == -1) return false;
        return Clone(*extra, extra -> LeftChild(extra -> Root()), c, 0) && Clone(source, old, c, 1) && Clone(source, other, i, 1 - branch);
    }
    if (e == -1) return true;
    int i = Allocate(parent, side, source.tree -> nodes[e] -> data);
    return i != -1 && Clone(source, source.LeftChild(e), i, 0, extra, target, branch) && Clone(source, source.RightChild(e), i, 1, extra, target, branch);
}

// 读取扩展先序 / Read extended preorder. Time: O(nC).
template <typename T>
bool BiTree<T>::Build(const T* values, const bool* present, int count, int& k, int parent, int side) {
    if (k >= count) return false;
    int pos = k ++;
    if (!present[pos]) return true;
    int e = Allocate(parent, side, values[pos]);
    return e != -1 && Build(values, present, count, k, e, 0) && Build(values, present, count, k, e, 1);
}

// 删除子树 / Remove subtree. Time: O(n).
template <typename T>
void BiTree<T>::Remove(int e) {
    if (!Valid(e)) return;
    Remove(LeftChild(e)); Remove(RightChild(e));
    tree -> nodes[e].reset();
}

// 求深度 / Compute depth. Time: O(n).
template <typename T>
int BiTree<T>::Depth(int e) const {
    if (!Valid(e)) return 0;
    int l = Depth(LeftChild(e)), r = Depth(RightChild(e));
    return 1 + (l > r ? l : r);
}

// 递归遍历 / Recursive traversal. Time: O(n).
template <typename T>
bool BiTree<T>::Walk(int e, bool (*visit)(const T&), int order) const {
    if (!Valid(e)) return true;
    if (order == 0 && !visit(tree -> nodes[e] -> data)) return false;
    if (!Walk(LeftChild(e), visit, order)) return false;
    if (order == 1 && !visit(tree -> nodes[e] -> data)) return false;
    if (!Walk(RightChild(e), visit, order)) return false;
    return order != 2 || visit(tree -> nodes[e] -> data);
}

// 交换存储所有权 / Swap storage ownership. Time: O(1).
template <typename T>
void BiTree<T>::Adopt(BiTree& other) noexcept {
    tree.swap(other.tree);
}

// 创建空树 / Create empty tree. Time: O(C).
template <typename T>
BiTree<T>::BiTree() {

}

// 初始化 / Initialize tree. Time: O(C).
template <typename T>
void BiTree<T>::InitBiTree() {
    ClearBiTree();
}

// 清空树 / Clear tree. Time: O(C).
template <typename T>
void BiTree<T>::ClearBiTree() {
    tree = std::make_unique<BiTreeData<T>>();
}

// 销毁树 / Destroy tree. Time: O(C).
template <typename T>
void BiTree<T>::DestroyBiTree() {
    ClearBiTree();
}

// 判空 / Check empty. Time: O(1).
template <typename T>
bool BiTree<T>::BiTreeEmpty() const noexcept {
    return tree -> root == -1;
}

// 求根 / Get root. Time: O(1).
template <typename T>
int BiTree<T>::Root() const noexcept {
    return tree -> root;
}

// 取值 / Read value. Time: O(1).
template <typename T>
bool BiTree<T>::Value(int e, T& value) const {
    if (!Valid(e)) return false;
    value = tree -> nodes[e] -> data;
    return true;
}

// 赋值 / Assign value. Time: O(1).
template <typename T>
bool BiTree<T>::Assign(int e, const T& value) {
    if (!Valid(e)) return false;
    tree -> nodes[e] -> data = value;
    return true;
}

// 求孩子 / Get child. Time: O(1).
template <typename T>
int BiTree<T>::LeftChild(int e) const noexcept {
    if (!Valid(e)) return -1;
    return Id(tree -> nodes[e] -> lchild);
}

// 求孩子 / Get child. Time: O(1).
template <typename T>
int BiTree<T>::RightChild(int e) const noexcept {
    if (!Valid(e)) return -1;
    return Id(tree -> nodes[e] -> rchild);
}

// 求双亲 / Get parent. Time: O(C).
template <typename T>
int BiTree<T>::Parent(int e) const noexcept {
    if (!Valid(e)) return -1;
    for (int i = 0; i < 100; i ++) {
        if (LeftChild(i) == e || RightChild(i) == e) return i;
    }
    return -1;
}

// 求兄弟 / Get sibling. Time: O(C).
template <typename T>
int BiTree<T>::LeftSibling(int e) const noexcept {
    int p = Parent(e);
    return p != -1 && RightChild(p) == e ? LeftChild(p) : -1;
}

// 求兄弟 / Get sibling. Time: O(C).
template <typename T>
int BiTree<T>::RightSibling(int e) const noexcept {
    int p = Parent(e);
    return p != -1 && LeftChild(p) == e ? RightChild(p) : -1;
}

// 求深度 / Get depth. Time: O(n).
template <typename T>
int BiTree<T>::BiTreeDepth() const {
    return Depth(Root());
}

// 按扩展先序建树 / Build from extended preorder. Time: O(nC).
template <typename T>
bool BiTree<T>::CreateBiTree(const T* values, const bool* present, int count) {
    if (!values || !present || count <= 0) return false;
    BiTree result;
    int k = 0;
    if (!result.Build(values, present, count, k, -1, 0) || k != count) return false;
    Adopt(result);
    return true;
}

// 插入子树，原子树接至新根右侧 / Insert subtree, attaching old subtree to its right. Time: O(nC).
template <typename T>
bool BiTree<T>::InsertChild(int e, int LR, const BiTree& c) {
    if (!Valid(e) || (LR != 0 && LR != 1) || c.BiTreeEmpty() || c.RightChild(c.Root()) != -1) return false;
    BiTree result;
    if (!result.Clone(*this, Root(), -1, 0, &c, e, LR)) return false;
    Adopt(result);
    return true;
}

// 删除子树 / Delete subtree. Time: O(n).
template <typename T>
bool BiTree<T>::DeleteChild(int e, int LR) {
    if (!Valid(e) || (LR != 0 && LR != 1)) return false;
    int c = LR == 0 ? LeftChild(e) : RightChild(e);
    Remove(c);
    Link(e, LR, -1);
    return true;
}

// 递归遍历 / Recursive traversal. Time: O(n).
template <typename T>
bool BiTree<T>::PreOrderTraverse(bool (*visit)(const T&)) const {
    return visit && Walk(Root(), visit, 0);
}

// 递归遍历 / Recursive traversal. Time: O(n).
template <typename T>
bool BiTree<T>::InOrderTraverse(bool (*visit)(const T&)) const {
    return visit && Walk(Root(), visit, 1);
}

// 递归遍历 / Recursive traversal. Time: O(n).
template <typename T>
bool BiTree<T>::PostOrderTraverse(bool (*visit)(const T&)) const {
    return visit && Walk(Root(), visit, 2);
}

// 层序遍历 / Level-order traversal. Time: O(n).
template <typename T>
bool BiTree<T>::LevelOrderTraverse(bool (*visit)(const T&)) const {
    if (!visit) return false;
    if (BiTreeEmpty()) return true;
    int q[100], front = 0, rear = 0;
    q[rear ++] = Root();
    while (front < rear) {
        int e = q[front ++];
        if (!visit(tree -> nodes[e] -> data)) return false;
        int l = LeftChild(e), r = RightChild(e);
        if (l != -1) q[rear ++] = l;
        if (r != -1) q[rear ++] = r;
    }
    return true;
}

// 非递归中序遍历 / Iterative inorder traversal. Time: O(n).
template <typename T>
bool BiTree<T>::InOrderTraverseNonRecursive(bool (*visit)(const T&)) const {
    if (!visit) return false;
    int stack[100], top = 0, e = Root();
    while (e != -1 || top != 0) {
        while (e != -1) { stack[top ++] = e; e = LeftChild(e); }
        e = stack[--top];
        if (!visit(tree -> nodes[e] -> data)) return false;
        e = RightChild(e);
    }
    return true;
}

}  // namespace dscpp

#endif  // DSCPP_BINARY_TREE_H_IMPL

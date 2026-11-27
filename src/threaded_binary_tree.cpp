// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_THREADED_BINARY_TREE_H_IMPL
#define DSCPP_THREADED_BINARY_TREE_H_IMPL

#include "../include/threaded_binary_tree.h"

namespace dscpp {

// 检查结点 / Validate node. Time: O(1).
template <typename T>
bool BiThrTree<T>::Valid(int e) const noexcept {
    return e >= 0 && e < 100 && tree -> nodes[e] != nullptr;
}

// 转换结点指针 / Convert node pointer. Time: O(1).
template <typename T>
int BiThrTree<T>::Id(const BiThrTreeNode<T>* p) const noexcept {
    return p ? p -> id : -1;
}

// 连接孩子 / Attach child. Time: O(1).
template <typename T>
void BiThrTree<T>::Link(int e, int side, int c) {
    if (side == 0) { tree -> nodes[e] -> lchild = c == -1 ? nullptr : tree -> nodes[c].get(); }
    else { tree -> nodes[e] -> rchild = c == -1 ? nullptr : tree -> nodes[c].get(); }
}

// 清除线索 / Remove threads. Time: O(C).
template <typename T>
void BiThrTree<T>::Unthread() noexcept {
    for (int i = 0; i < 100; i ++) {
        if (!Valid(i)) continue;
        auto& n = *tree -> nodes[i];
        if (n.LTag) n.lchild = nullptr;
        if (n.RTag) n.rchild = nullptr;
        n.LTag = n.RTag = false;
    }
    tree -> head.lchild = tree -> head.rchild = nullptr;
    tree -> order = -1;
}

// 建立单个结点的线索 / Thread one node. Time: O(1).
template <typename T>
void BiThrTree<T>::MarkThread(int e, int& pre) {
    auto* node = tree -> nodes[e].get();
    if (node -> lchild == nullptr) {
        node -> LTag = true;
        node -> lchild = pre == -1 ? &tree -> head : tree -> nodes[pre].get();
    }
    if (pre != -1 && tree -> nodes[pre] -> rchild == nullptr) {
        tree -> nodes[pre] -> RTag = true;
        tree -> nodes[pre] -> rchild = node;
    }
    pre = e;
}

// 按指定顺序线索化 / Thread in the selected order. Time: O(n).
template <typename T>
void BiThrTree<T>::Thread(int e, int& pre, int order) {
    if (!Valid(e)) return;
    int l = LeftChild(e), r = RightChild(e);
    if (order == 0) MarkThread(e, pre);
    Thread(l, pre, order);
    if (order == 1) MarkThread(e, pre);
    Thread(r, pre, order);
    if (order == 2) MarkThread(e, pre);
}

// 初始化头结点与线索 / Initialize header and threads. Time: O(C).
template <typename T>
void BiThrTree<T>::BuildThreads(int order) {
    if (tree -> order == order) return;
    Unthread();
    int pre = -1;
    Thread(Root(), pre, order);
    auto* head = &tree -> head;
    head -> lchild = Root() == -1 ? head : tree -> nodes[Root()].get();
    head -> rchild = pre == -1 ? head : tree -> nodes[pre].get();
    head -> RTag = true;
    if (pre != -1 && tree -> nodes[pre] -> rchild == nullptr) {
        tree -> nodes[pre] -> RTag = true;
        tree -> nodes[pre] -> rchild = head;
    }
    tree -> order = order;
}

// 求后序首结点 / Find first postorder node. Time: O(h).
template <typename T>
int BiThrTree<T>::FirstPost(int e) const noexcept {
    while (e != -1) {
        int l = LeftChild(e), r = RightChild(e);
        if (l == -1 && r == -1) break;
        e = l != -1 ? l : r;
    }
    return e;
}

// 分配结点 / Allocate a node. Time: O(C).
template <typename T>
int BiThrTree<T>::Allocate(int parent, int side, const T& value) {
    int i = 0;
    while (i < 100 && Valid(i)) i ++;
    if (i == 100) return -1;
    auto node = std::make_unique<BiThrTreeNode<T>>();
    node -> data = value;
    node -> id = i;
    tree -> nodes[i] = std::move(node);
    if (parent == -1) tree -> root = i;
    else Link(parent, side, i);
    return i;
}

// 复制子树 / Clone a subtree. Time: O(nC).
template <typename T>
bool BiThrTree<T>::Clone(const BiThrTree& source, int e, int parent, int side, const BiThrTree* extra, int target, int branch) {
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
bool BiThrTree<T>::Build(const T* values, const bool* present, int count, int& k, int parent, int side) {
    if (k >= count) return false;
    int pos = k ++;
    if (!present[pos]) return true;
    int e = Allocate(parent, side, values[pos]);
    return e != -1 && Build(values, present, count, k, e, 0) && Build(values, present, count, k, e, 1);
}

// 删除子树 / Remove subtree. Time: O(n).
template <typename T>
void BiThrTree<T>::Remove(int e) {
    if (!Valid(e)) return;
    Remove(LeftChild(e)); Remove(RightChild(e));
    tree -> nodes[e].reset();
}

// 求深度 / Compute depth. Time: O(n).
template <typename T>
int BiThrTree<T>::Depth(int e) const {
    if (!Valid(e)) return 0;
    int l = Depth(LeftChild(e)), r = Depth(RightChild(e));
    return 1 + (l > r ? l : r);
}

// 递归遍历 / Recursive traversal. Time: O(n).
template <typename T>
bool BiThrTree<T>::Walk(int e, bool (*visit)(const T&), int order) const {
    if (!Valid(e)) return true;
    if (order == 0 && !visit(tree -> nodes[e] -> data)) return false;
    if (!Walk(LeftChild(e), visit, order)) return false;
    if (order == 1 && !visit(tree -> nodes[e] -> data)) return false;
    if (!Walk(RightChild(e), visit, order)) return false;
    return order != 2 || visit(tree -> nodes[e] -> data);
}

// 交换存储所有权 / Swap storage ownership. Time: O(1).
template <typename T>
void BiThrTree<T>::Adopt(BiThrTree& other) noexcept {
    tree.swap(other.tree);
}

// 创建空树 / Create empty tree. Time: O(C).
template <typename T>
BiThrTree<T>::BiThrTree() {

}

// 初始化 / Initialize tree. Time: O(C).
template <typename T>
void BiThrTree<T>::InitBiTree() {
    ClearBiTree();
}

// 清空树 / Clear tree. Time: O(C).
template <typename T>
void BiThrTree<T>::ClearBiTree() {
    tree = std::make_unique<BiThrTreeData<T>>();
}

// 销毁树 / Destroy tree. Time: O(C).
template <typename T>
void BiThrTree<T>::DestroyBiTree() {
    ClearBiTree();
}

// 判空 / Check empty. Time: O(1).
template <typename T>
bool BiThrTree<T>::BiTreeEmpty() const noexcept {
    return tree -> root == -1;
}

// 求根 / Get root. Time: O(1).
template <typename T>
int BiThrTree<T>::Root() const noexcept {
    return tree -> root;
}

// 取值 / Read value. Time: O(1).
template <typename T>
bool BiThrTree<T>::Value(int e, T& value) const {
    if (!Valid(e)) return false;
    value = tree -> nodes[e] -> data;
    return true;
}

// 赋值 / Assign value. Time: O(1).
template <typename T>
bool BiThrTree<T>::Assign(int e, const T& value) {
    if (!Valid(e)) return false;
    tree -> nodes[e] -> data = value;
    return true;
}

// 求孩子 / Get child. Time: O(1).
template <typename T>
int BiThrTree<T>::LeftChild(int e) const noexcept {
    if (!Valid(e)) return -1;
    if (tree -> nodes[e] -> LTag) return -1;
    return Id(tree -> nodes[e] -> lchild);
}

// 求孩子 / Get child. Time: O(1).
template <typename T>
int BiThrTree<T>::RightChild(int e) const noexcept {
    if (!Valid(e)) return -1;
    if (tree -> nodes[e] -> RTag) return -1;
    return Id(tree -> nodes[e] -> rchild);
}

// 求双亲 / Get parent. Time: O(C).
template <typename T>
int BiThrTree<T>::Parent(int e) const noexcept {
    if (!Valid(e)) return -1;
    for (int i = 0; i < 100; i ++) {
        if (LeftChild(i) == e || RightChild(i) == e) return i;
    }
    return -1;
}

// 求兄弟 / Get sibling. Time: O(C).
template <typename T>
int BiThrTree<T>::LeftSibling(int e) const noexcept {
    int p = Parent(e);
    return p != -1 && RightChild(p) == e ? LeftChild(p) : -1;
}

// 求兄弟 / Get sibling. Time: O(C).
template <typename T>
int BiThrTree<T>::RightSibling(int e) const noexcept {
    int p = Parent(e);
    return p != -1 && LeftChild(p) == e ? RightChild(p) : -1;
}

// 求深度 / Get depth. Time: O(n).
template <typename T>
int BiThrTree<T>::BiTreeDepth() const {
    return Depth(Root());
}

// 按扩展先序建树 / Build from extended preorder. Time: O(nC).
template <typename T>
bool BiThrTree<T>::CreateBiTree(const T* values, const bool* present, int count) {
    if (!values || !present || count <= 0) return false;
    BiThrTree result;
    int k = 0;
    if (!result.Build(values, present, count, k, -1, 0) || k != count) return false;
    Adopt(result);
    return true;
}

// 插入子树，原子树接至新根右侧 / Insert subtree, attaching old subtree to its right. Time: O(nC).
template <typename T>
bool BiThrTree<T>::InsertChild(int e, int LR, const BiThrTree& c) {
    if (!Valid(e) || (LR != 0 && LR != 1) || c.BiTreeEmpty() || c.RightChild(c.Root()) != -1) return false;
    BiThrTree result;
    if (!result.Clone(*this, Root(), -1, 0, &c, e, LR)) return false;
    Adopt(result);
    return true;
}

// 删除子树 / Delete subtree. Time: O(n).
template <typename T>
bool BiThrTree<T>::DeleteChild(int e, int LR) {
    if (!Valid(e) || (LR != 0 && LR != 1)) return false;
    Unthread();
    int c = LR == 0 ? LeftChild(e) : RightChild(e);
    Remove(c);
    Link(e, LR, -1);
    return true;
}

// 递归遍历 / Recursive traversal. Time: O(n).
template <typename T>
bool BiThrTree<T>::PreOrderTraverse(bool (*visit)(const T&)) const {
    return visit && Walk(Root(), visit, 0);
}

// 递归遍历 / Recursive traversal. Time: O(n).
template <typename T>
bool BiThrTree<T>::InOrderTraverse(bool (*visit)(const T&)) const {
    return visit && Walk(Root(), visit, 1);
}

// 递归遍历 / Recursive traversal. Time: O(n).
template <typename T>
bool BiThrTree<T>::PostOrderTraverse(bool (*visit)(const T&)) const {
    return visit && Walk(Root(), visit, 2);
}

// 层序遍历 / Level-order traversal. Time: O(n).
template <typename T>
bool BiThrTree<T>::LevelOrderTraverse(bool (*visit)(const T&)) const {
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
bool BiThrTree<T>::InOrderTraverseNonRecursive(bool (*visit)(const T&)) const {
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

// 中序线索化 / Build inorder threads. Time: O(C).
template <typename T>
void BiThrTree<T>::InOrderThreading() {
    BuildThreads(1);
}

// 线索中序遍历 / Threaded inorder traversal. Time: O(n).
template <typename T>
bool BiThrTree<T>::InOrderTraverse_Thr(bool (*visit)(const T&)) {
    if (!visit) return false;
    InOrderThreading();
    int e = Root();
    while (e != -1) {
        while (LeftChild(e) != -1) e = LeftChild(e);
        if (!visit(tree -> nodes[e] -> data)) return false;
        while (tree -> nodes[e] -> RTag && Id(tree -> nodes[e] -> rchild) != -1) {
            e = Id(tree -> nodes[e] -> rchild);
            if (!visit(tree -> nodes[e] -> data)) return false;
        }
        e = RightChild(e);
    }
    return true;
}

// 先序线索化 / Build preorder threads. Time: O(C).
template <typename T>
void BiThrTree<T>::PreOrderThreading() {
    BuildThreads(0);
}

// 后序线索化 / Build postorder threads. Time: O(C).
template <typename T>
void BiThrTree<T>::PostOrderThreading() {
    BuildThreads(2);
}

// 线索先序遍历 / Threaded preorder traversal. Time: O(n).
template <typename T>
bool BiThrTree<T>::PreOrderTraverse_Thr(bool (*visit)(const T&)) {
    if (!visit) return false;
    PreOrderThreading();
    int e = Root();
    while (e != -1) {
        if (!visit(tree -> nodes[e] -> data)) return false;
        int l = LeftChild(e);
        e = l != -1 ? l : Id(tree -> nodes[e] -> rchild);
    }
    return true;
}

// 线索后序遍历 / Threaded postorder traversal. Time: O(nC).
template <typename T>
bool BiThrTree<T>::PostOrderTraverse_Thr(bool (*visit)(const T&)) {
    if (!visit) return false;
    PostOrderThreading();
    int e = FirstPost(Root());
    while (e != -1) {
        if (!visit(tree -> nodes[e] -> data)) return false;
        if (e == Root()) break;
        if (tree -> nodes[e] -> RTag) e = Id(tree -> nodes[e] -> rchild);
        else {
            int p = Parent(e);
            int r = RightChild(p);
            e = r == -1 || r == e ? p : FirstPost(r);
        }
    }
    return true;
}

}  // namespace dscpp

#endif  // DSCPP_THREADED_BINARY_TREE_H_IMPL

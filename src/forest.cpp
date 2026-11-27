// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_FOREST_H_IMPL
#define DSCPP_FOREST_H_IMPL

#include "../include/forest.h"

namespace dscpp {

// 按孩子兄弟关系生成扩展先序 / Encode child-sibling preorder. Time: O(n^2).
template <typename T>
void Forest<T>::Encode(const T* values, const int* parents, int n, int parent, int start,
                T* seq, bool* present, int& k) const {
    int i = start;
    while (i < n && parents[i] != parent) i ++;
    if (i == n) {
        present[k ++] = false;
        return;
    }
    seq[k] = values[i];
    present[k ++] = true;
    Encode(values, parents, n, i, 0, seq, present, k);
    Encode(values, parents, n, parent, i + 1, seq, present, k);
}

// 复制二叉树的扩展先序 / Copy expanded binary preorder. Time: O(n).
template <typename T>
void Forest<T>::EncodeBinary(const BiTree<T>& source, int e, T* seq, bool* present, int& k) {
    present[k] = e != -1;
    if (e == -1) { k ++; return; }
    source.Value(e, seq[k ++]);
    EncodeBinary(source, source.LeftChild(e), seq, present, k);
    EncodeBinary(source, source.RightChild(e), seq, present, k);
}

// 将普通树展开为双亲定义 / Export a general tree as parent indices. Time: O(nC).
template <typename T>
void Forest<T>::ExportTree(const CSTree<T>& source, int e, int parent, T* values, int* parents, int& n) {
    if (e == -1) return;
    int k = n ++;
    source.Value(e, values[k]);
    parents[k] = parent;
    for (int c = source.LeftChild(e); c != -1; c = source.RightSibling(c)) {
        ExportTree(source, c, k, values, parents, n);
    }
}

// 将孩子兄弟二叉树展开为双亲定义 / Decode child-sibling tree. Time: O(n).
template <typename T>
void Forest<T>::Decode(const BiTree<T>& source, int e, int parent, T* values, int* parents, int& n) {
    while (e != -1) {
        int k = n ++;
        source.Value(e, values[k]);
        parents[k] = parent;
        Decode(source, source.LeftChild(e), k, values, parents, n);
        e = source.RightChild(e);
    }
}

// 创建空森林 / Create empty forest. Time: O(C).
template <typename T>
Forest<T>::Forest() {

}

// 初始化森林 / Initialize forest. Time: O(C).
template <typename T>
void Forest<T>::InitForest() {
    ClearForest();
}

// 清空森林 / Clear forest. Time: O(C).
template <typename T>
void Forest<T>::ClearForest() {
    data.tree.ClearBiTree();
}

// 销毁森林 / Destroy forest. Time: O(C).
template <typename T>
void Forest<T>::DestroyForest() {
    ClearForest();
}

// 判断森林为空 / Check empty forest. Time: O(1).
template <typename T>
bool Forest<T>::ForestEmpty() const noexcept {
    return data.tree.BiTreeEmpty();
}

// 统计树的棵数 / Count trees. Time: O(n).
template <typename T>
int Forest<T>::TreeCount() const noexcept {
    int count = 0;
    for (int e = data.tree.Root(); e != -1; e = data.tree.RightChild(e)) count ++;
    return count;
}

// 根据双亲定义建森林 / Build forest from parent indices. Time: O(nC).
template <typename T>
bool Forest<T>::CreateForest(const T* values, const int* parents, int n) {
    if (n < 0 || n > 100 || (n && (!values || !parents))) return false;
    for (int i = 0; i < n; i ++) {
        if (parents[i] < -1 || parents[i] >= n || parents[i] == i) return false;
    }
    for (int i = 0; i < n; i ++) {
        int e = i, steps = 0;
        while (e != -1 && steps < n) { e = parents[e]; steps ++; }
        if (e != -1) return false;
    }
    T seq[201]{};
    bool present[201]{};
    int k = 0;
    Encode(values, parents, n, -1, 0, seq, present, k);
    return data.tree.CreateBiTree(seq, present, k);
}

// 森林转换为二叉树 / Convert forest to binary tree. Time: O(nC).
template <typename T>
bool Forest<T>::ForestToBiTree(BiTree<T>& target) const {
    T seq[201]{};
    bool present[201]{};
    int k = 0;
    EncodeBinary(data.tree, data.tree.Root(), seq, present, k);
    return target.CreateBiTree(seq, present, k);
}

// 二叉树转换为森林 / Convert binary tree to forest. Time: O(nC).
template <typename T>
bool Forest<T>::BiTreeToForest(const BiTree<T>& source) {
    T seq[201]{};
    bool present[201]{};
    int k = 0;
    EncodeBinary(source, source.Root(), seq, present, k);
    return data.tree.CreateBiTree(seq, present, k);
}

// 追加一棵树 / Append a tree. Time: O(nC).
template <typename T>
bool Forest<T>::AppendTree(const CSTree<T>& source) {
    if (source.TreeEmpty()) return false;
    T values[200]{};
    int parents[200]{};
    int n = 0;
    Decode(data.tree, data.tree.Root(), -1, values, parents, n);
    ExportTree(source, source.Root(), -1, values, parents, n);
    return CreateForest(values, parents, n);
}

// 提取第 i 棵树 / Extract ith tree. Time: O(nC).
template <typename T>
bool Forest<T>::GetTree(int i, CSTree<T>& target) const {
    if (i < 1) return false;
    int e = data.tree.Root();
    while (e != -1 && i > 1) { e = data.tree.RightChild(e); i --; }
    if (e == -1) return false;
    T values[100]{};
    int parents[100]{};
    int n = 1;
    data.tree.Value(e, values[0]);
    parents[0] = -1;
    Decode(data.tree, data.tree.LeftChild(e), 0, values, parents, n);
    return target.CreateTree(values, parents, n);
}

// 森林先序遍历 / Forest preorder traversal. Time: O(n).
template <typename T>
bool Forest<T>::PreOrderTraverse(bool (*visit)(const T&)) const {
    return data.tree.PreOrderTraverse(visit);
}

// 森林中序遍历 / Forest inorder traversal. Time: O(n).
template <typename T>
bool Forest<T>::InOrderTraverse(bool (*visit)(const T&)) const {
    return data.tree.InOrderTraverse(visit);
}

}  // namespace dscpp

#endif  // DSCPP_FOREST_H_IMPL

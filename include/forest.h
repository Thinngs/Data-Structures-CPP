// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_FOREST_H
#define DSCPP_FOREST_H

#include "binary_tree.h"
#include "child_sibling_tree.h"
#include <memory>
#include <utility>

namespace dscpp {

// C = 100 为本模块容量；结点位序从 0 开始，-1 表示空。
// C = 100 is the capacity; node indices are 0-based, and -1 means absent.

// 森林的孩子兄弟存储 / Child-sibling storage of a forest.
template <typename T>
struct ForestData {
    BiTree<T> tree;
};

template <typename T>
class Forest {
private:
    ForestData<T> data;

    // 按孩子兄弟关系生成扩展先序 / Encode child-sibling preorder. Time: O(n^2).
    void Encode(const T* values, const int* parents, int n, int parent, int start,
                T* seq, bool* present, int& k) const;

    // 复制二叉树的扩展先序 / Copy expanded binary preorder. Time: O(n).
    static void EncodeBinary(const BiTree<T>& source, int e, T* seq, bool* present, int& k);

    // 将普通树展开为双亲定义 / Export a general tree as parent indices. Time: O(nC).
    static void ExportTree(const CSTree<T>& source, int e, int parent, T* values, int* parents, int& n);

    // 将孩子兄弟二叉树展开为双亲定义 / Decode child-sibling tree. Time: O(n).
    static void Decode(const BiTree<T>& source, int e, int parent, T* values, int* parents, int& n);

public:
    Forest(const Forest&) = delete;
    Forest& operator=(const Forest&) = delete;

    // 创建空森林 / Create empty forest. Time: O(C).
    Forest();

    // 初始化森林 / Initialize forest. Time: O(C).
    void InitForest();

    // 清空森林 / Clear forest. Time: O(C).
    void ClearForest();

    // 销毁森林 / Destroy forest. Time: O(C).
    void DestroyForest();

    // 判断森林为空 / Check empty forest. Time: O(1).
    bool ForestEmpty() const noexcept;

    // 统计树的棵数 / Count trees. Time: O(n).
    int TreeCount() const noexcept;

    // 根据双亲定义建森林 / Build forest from parent indices. Time: O(nC).
    bool CreateForest(const T* values, const int* parents, int n);

    // 森林转换为二叉树 / Convert forest to binary tree. Time: O(nC).
    bool ForestToBiTree(BiTree<T>& target) const;

    // 二叉树转换为森林 / Convert binary tree to forest. Time: O(nC).
    bool BiTreeToForest(const BiTree<T>& source);

    // 追加一棵树 / Append a tree. Time: O(nC).
    bool AppendTree(const CSTree<T>& source);

    // 提取第 i 棵树 / Extract ith tree. Time: O(nC).
    bool GetTree(int i, CSTree<T>& target) const;

    // 森林先序遍历 / Forest preorder traversal. Time: O(n).
    bool PreOrderTraverse(bool (*visit)(const T&)) const;

    // 森林中序遍历 / Forest inorder traversal. Time: O(n).
    bool InOrderTraverse(bool (*visit)(const T&)) const;

};

}  // namespace dscpp

// 模板定义必须可见 / Template definitions must be visible to callers.
#include "../src/forest.cpp"

#endif  // DSCPP_FOREST_H

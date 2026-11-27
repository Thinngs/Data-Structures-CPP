// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_HUFFMAN_TREE_H
#define DSCPP_HUFFMAN_TREE_H

#include <memory>

namespace dscpp {

// 哈夫曼结点 / Huffman node (1-based indices, 0 means absent).
struct HTNode {
    long long weight = 0;
    int parent = 0;
    int lchild = 0;
    int rchild = 0;
};

// 哈夫曼树的顺序存储 / Sequential storage of a Huffman tree.
struct HuffmanTreeData {
    std::unique_ptr<HTNode[]> nodes;
    int leafCount = 0;
    int nodeCount = 0;
};

class HuffmanTree {
private:
    HuffmanTreeData tree;

    // 选取两个权值最小的无双亲结点 / Select two minimum unparented nodes. Time: O(n).
    static void Select(const HTNode* nodes, int end, int& s1, int& s2) noexcept;

public:
    // 创建空树 / Create empty tree. Time: O(1).
    HuffmanTree() = default;

    HuffmanTree(const HuffmanTree&) = delete;
    HuffmanTree& operator=(const HuffmanTree&) = delete;

    // 构造哈夫曼树 / Build Huffman tree. Time: O(n^2).
    bool CreateHuffmanTree(const long long* weights, int n);

    // 获取指定叶子的编码 / Obtain code for a leaf. Time: O(h).
    bool HuffmanCoding(int leaf, char* code, int capacity) const;

    // 获取带权路径长度，溢出时返回 false / Get weighted path length; reject overflow. Time: O(n).
    bool WPL(long long& value) const noexcept;

    // 求根 / Get root. Time: O(1).
    int Root() const noexcept;

    // 读取结点 / Read node. Time: O(1).
    bool GetNode(int i, HTNode& value) const noexcept;

    // 获取叶子数 / Get leaf count. Time: O(1).
    int LeafCount() const noexcept;

    // 清空树 / Clear tree. Time: O(1).
    void ClearTree() noexcept;
};

}  // namespace dscpp

#endif  // DSCPP_HUFFMAN_TREE_H

// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#include "../include/huffman_tree.h"

#include <climits>
#include <utility>

namespace dscpp {

// 选取两个权值最小的无双亲结点 / Select two minimum unparented nodes. Time: O(n).
void HuffmanTree::Select(const HTNode* nodes, int end, int& s1, int& s2) noexcept {
    s1 = s2 = 0;

    for (int i = 1; i <= end; i ++) {
        if (nodes[i].parent != 0) continue;
        if (s1 == 0 || nodes[i].weight < nodes[s1].weight) {
            s2 = s1;
            s1 = i;
        }
        else if (s2 == 0 || nodes[i].weight < nodes[s2].weight) {
            s2 = i;
        }
    }
}

// 构造哈夫曼树 / Build Huffman tree. Time: O(n^2).
bool HuffmanTree::CreateHuffmanTree(const long long* weights, int n) {
    if (!weights || n < 1 || n > INT_MAX / 2) return false;
    HuffmanTreeData result;
    result.leafCount = n;
    result.nodeCount = 2 * n - 1;
    result.nodes = std::make_unique<HTNode[]>(static_cast<std::size_t>(result.nodeCount) + 1);

    for (int i = 1; i <= n; i ++) {
        if (weights[i - 1] < 0) return false;
        result.nodes[i].weight = weights[i - 1];
    }

    for (int i = n + 1; i <= result.nodeCount; i ++) {
        int s1, s2;
        Select(result.nodes.get(), i - 1, s1, s2);
        if (result.nodes[s1].weight > LLONG_MAX - result.nodes[s2].weight) return false;
        result.nodes[s1].parent = i;
        result.nodes[s2].parent = i;
        result.nodes[i].lchild = s1;
        result.nodes[i].rchild = s2;
        result.nodes[i].weight = result.nodes[s1].weight + result.nodes[s2].weight;
    }

    tree = std::move(result);
    return true;
}

// 获取指定叶子的编码 / Obtain code for a leaf. Time: O(h).
bool HuffmanTree::HuffmanCoding(int leaf, char* code, int capacity) const {
    if (leaf < 1 || leaf > tree.leafCount || !code || capacity < 1) return false;
    int len = 0;
    for (int e = leaf; tree.nodes[e].parent != 0; e = tree.nodes[e].parent) len ++;
    if (len == 0) {
        if (capacity < 2) return false;
        code[0] = '0';
        code[1] = '\0';
        return true;
    }
    if (capacity <= len) return false;
    code[len] = '\0';
    int e = leaf;
    while (tree.nodes[e].parent != 0) {
        int p = tree.nodes[e].parent;
        code[--len] = tree.nodes[p].lchild == e ? '0' : '1';
        e = p;
    }
    return true;
}

// 获取带权路径长度 / Get weighted path length. Time: O(n).
bool HuffmanTree::WPL(long long& value) const noexcept {
    if (tree.nodeCount == 0) return false;
    long long sum = 0;
    for (int i = tree.leafCount + 1; i <= tree.nodeCount; i ++) {
        if (tree.nodes[i].weight > LLONG_MAX - sum) return false;
        sum += tree.nodes[i].weight;
    }
    value = sum;
    return true;
}

// 求根 / Get root. Time: O(1).
int HuffmanTree::Root() const noexcept { return tree.nodeCount; }

// 读取结点 / Read node. Time: O(1).
bool HuffmanTree::GetNode(int i, HTNode& value) const noexcept {
    if (i < 1 || i > tree.nodeCount) return false;
    value = tree.nodes[i];
    return true;
}

// 获取叶子数 / Get leaf count. Time: O(1).
int HuffmanTree::LeafCount() const noexcept { return tree.leafCount; }

// 清空树 / Clear tree. Time: O(1).
void HuffmanTree::ClearTree() noexcept { tree = HuffmanTreeData{}; }

}  // namespace dscpp

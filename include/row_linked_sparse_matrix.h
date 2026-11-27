// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_ROW_LINKED_SPARSE_MATRIX_H
#define DSCPP_ROW_LINKED_SPARSE_MATRIX_H

#include <ostream>
#include "triple_sparse_matrix.h"

namespace dscpp {

// 非零元链结点 / Linked nonzero element node.
template <typename T>
struct RowMatrixNode {
    int j = 0;
    T e{};
    RowMatrixNode<T>* right = nullptr;
};

// 稀疏矩阵存储结构 / Sparse matrix storage structure.
template <typename T>
struct RowLinkedMatrixData {
    RowMatrixNode<T>** rhead = nullptr;
    int mu = 0;
    int nu = 0;
    int tu = 0;
};

template <typename T>
class RowLinkedMatrix {
private:
    RowLinkedMatrixData<T> data;

    using Cursor = const RowMatrixNode<T>*;

    // 交换存储所有权 / Swap storage ownership. Time: O(1).
    void Swap(RowLinkedMatrix& other) noexcept;

    // 初始化空矩阵（仅用于空对象）/ Initialize an empty matrix. Time: O(m + n).
    bool Initialize(int rows, int cols);

    // 检查矩阵下标（从1开始）/ Validate matrix indices (1-based). Time: O(1).
    bool Valid(int i, int j) const noexcept;

    // 取得行首游标 / Get row cursor. Time: O(1).
    Cursor Begin(int row) const noexcept;

    // 判断游标是否有效 / Check row cursor. Time: O(1).
    bool Has(Cursor p, int /*row*/) const noexcept;

    // 读取游标列号 / Read cursor column. Time: O(1).
    int Column(Cursor p) const noexcept;

    // 读取游标元素 / Read cursor element. Time: O(1).
    const T& Element(Cursor p) const noexcept;

    // 移动游标 / Advance cursor. Time: O(1).
    void Advance(Cursor& p) const noexcept;

    // 插入非零元 / Insert a nonzero entry. Time: O(t+1) worst case.
    void Append(int i, int j, const T& value);

    // 按行归并两个矩阵 / Merge two matrices row by row. Time: O(m*log(t+1)+t+u+result insertion costs).
    bool Combine(const RowLinkedMatrix& M, const RowLinkedMatrix& N, bool subtract);


public:
    // 创建空结构 / Create an empty structure. Time: O(1).
    RowLinkedMatrix() = default;

    RowLinkedMatrix(const RowLinkedMatrix&) = delete;
    RowLinkedMatrix& operator=(const RowLinkedMatrix&) = delete;

    // 释放稀疏矩阵 / Release sparse matrix. Time: O(t + m + n).
    ~RowLinkedMatrix();

    // 销毁稀疏矩阵 / Destroy sparse matrix. Time: O(t + m + n).
    void DestroySMatrix() noexcept;

    // 建立稀疏矩阵（重复坐标以最后一次为准）/ Create sparse matrix (last duplicate wins). Time: O(m+n+k*(m+k+1)).
    bool CreateSMatrix(int rows, int cols, const Triple<T>* entries = nullptr, int count = 0);

    // 读取矩阵元素（缺省为零）/ Read matrix entry (zero if absent). Time: O(t+1) worst case.
    bool Value(int i, int j, T& value) const;

    // 赋值、插入或删除零元 / Assign, insert or remove a zero entry. Time: O(t+1) worst case.
    bool Assign(int i, int j, const T& value);

    // 获取行数 / Get row count. Time: O(1).
    int Rows() const noexcept;

    // 获取列数 / Get column count. Time: O(1).
    int Cols() const noexcept;

    // 获取非零元个数 / Get nonzero count. Time: O(1).
    int NonZeroCount() const noexcept;

    // 复制矩阵 / Copy matrix. Time: O(m+n+t²+1) worst case.
    bool CopySMatrix(const RowLinkedMatrix& M);

    // 按矩阵形式输出到指定流 / Write the dense matrix to a stream. Time: O(m*n + m*log(t+1)).
    void PrintSMatrix(std::ostream& out) const;

    // 矩阵相加 / Add matrices. Time: same as Combine.
    bool AddSMatrix(const RowLinkedMatrix& M, const RowLinkedMatrix& N);

    // 矩阵相减 / Subtract matrices. Time: same as Combine.
    bool SubSMatrix(const RowLinkedMatrix& M, const RowLinkedMatrix& N);

    // 逐行累加非零乘积 / Multiply using row accumulators. Time: O(m*n + (m+t)*log(u+1) + P + result insertion costs).
    bool MultSMatrix(const RowLinkedMatrix& M, const RowLinkedMatrix& N);

    // 普通转置 / Transpose matrix. Time: O(m+n+t²+1) worst case.
    bool TransposeSMatrix(const RowLinkedMatrix& M);

    // 转置（课件ADT名称）/ Transpose (lecture ADT name). Time: same as TransposeSMatrix.
    bool TransSMatrix(const RowLinkedMatrix& M);


};

}  // namespace dscpp

// 模板定义必须可见 / Template definitions must be visible to callers.
#include "../src/row_linked_sparse_matrix.cpp"

#endif  // DSCPP_ROW_LINKED_SPARSE_MATRIX_H

// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_ROW_LOGICAL_SPARSE_MATRIX_H
#define DSCPP_ROW_LOGICAL_SPARSE_MATRIX_H

#include <ostream>
#include "triple_sparse_matrix.h"

namespace dscpp {

// 稀疏矩阵存储结构 / Sparse matrix storage structure.
template <typename T>
struct RLSMatrixData {
    Triple<T>* data = nullptr;
    int capacity = 0;
    int* rpos = nullptr;
    int mu = 0;
    int nu = 0;
    int tu = 0;
};

template <typename T>
class RLSMatrix {
private:
    RLSMatrixData<T> data;

    using Cursor = int;

    // 交换存储所有权 / Swap storage ownership. Time: O(1).
    void Swap(RLSMatrix& other) noexcept;

    // 初始化空矩阵（仅用于空对象）/ Initialize an empty matrix. Time: O(m + n).
    bool Initialize(int rows, int cols);

    // 检查矩阵下标（从1开始）/ Validate matrix indices (1-based). Time: O(1).
    bool Valid(int i, int j) const noexcept;

    // 扩大三元组容量 / Grow triple storage. Time: O(t).
    void Reserve(int required);

    // 二分定位三元组 / Locate a triple by binary search. Time: O(log(t+1)).
    int LowerBound(int i, int j) const noexcept;

    // 重建行首位置表（含末尾哨兵）/ Rebuild row offsets with sentinel. Time: O(m+t).
    void Reindex() noexcept;

    // 按行序追加非零元 / Append a nonzero entry in row-major order. Amortized time: O(1).
    void Append(int i, int j, const T& value);

    // 取得行首游标 / Get row cursor. Time: O(1).
    Cursor Begin(int row) const noexcept;

    // 判断游标是否在当前行 / Check row cursor. Time: O(1).
    bool Has(Cursor p, int row) const noexcept;

    // 读取游标列号 / Read cursor column. Time: O(1).
    int Column(Cursor p) const noexcept;

    // 读取游标元素 / Read cursor element. Time: O(1).
    const T& Element(Cursor p) const noexcept;

    // 移动游标 / Advance cursor. Time: O(1).
    void Advance(Cursor& p) const noexcept;

    // 按行归并两个矩阵 / Merge two matrices row by row. Time: O(m*log(t+1)+t+u+result insertion costs).
    bool Combine(const RLSMatrix& M, const RLSMatrix& N, bool subtract);


public:
    // 创建空结构 / Create an empty structure. Time: O(1).
    RLSMatrix() = default;

    RLSMatrix(const RLSMatrix&) = delete;
    RLSMatrix& operator=(const RLSMatrix&) = delete;

    // 释放稀疏矩阵 / Release sparse matrix. Time: O(t + m + n).
    ~RLSMatrix();

    // 销毁稀疏矩阵 / Destroy sparse matrix. Time: O(t + m + n).
    void DestroySMatrix() noexcept;

    // 建立稀疏矩阵（重复坐标以最后一次为准）/ Create sparse matrix (last duplicate wins). Time: O(m+n+k*(m+k+1)).
    bool CreateSMatrix(int rows, int cols, const Triple<T>* entries = nullptr, int count = 0);

    // 读取矩阵元素（缺省为零）/ Read matrix entry (zero if absent). Time: O(log(t+1)).
    bool Value(int i, int j, T& value) const;

    // 赋值、插入或删除零元 / Assign, insert or remove a zero entry. Time: O(m+t+1).
    bool Assign(int i, int j, const T& value);

    // 获取行数 / Get row count. Time: O(1).
    int Rows() const noexcept;

    // 获取列数 / Get column count. Time: O(1).
    int Cols() const noexcept;

    // 获取非零元个数 / Get nonzero count. Time: O(1).
    int NonZeroCount() const noexcept;

    // 复制矩阵 / Copy matrix. Time: O(m+t+1).
    bool CopySMatrix(const RLSMatrix& M);

    // 按矩阵形式输出到指定流 / Write the dense matrix to a stream. Time: O(m*n + m*log(t+1)).
    void PrintSMatrix(std::ostream& out) const;

    // 矩阵相加 / Add matrices. Time: same as Combine.
    bool AddSMatrix(const RLSMatrix& M, const RLSMatrix& N);

    // 矩阵相减 / Subtract matrices. Time: same as Combine.
    bool SubSMatrix(const RLSMatrix& M, const RLSMatrix& N);

    // 逐行累加非零乘积 / Multiply using row accumulators. Time: O(m*n + (m+t)*log(u+1) + P + result insertion costs).
    bool MultSMatrix(const RLSMatrix& M, const RLSMatrix& N);

    // 普通转置 / Transpose matrix. Time: O(n*(t+1)+m).
    bool TransposeSMatrix(const RLSMatrix& M);

    // 转置（课件ADT名称）/ Transpose (lecture ADT name). Time: same as TransposeSMatrix.
    bool TransSMatrix(const RLSMatrix& M);

    // 快速转置（num、cpot）/ Fast transpose using column counts and offsets. Time: O(n+t+m) including old storage release.
    bool FastTransposeSMatrix(const RLSMatrix& M);

    // 普通转置（课件算法名）/ Ordinary transpose (lecture algorithm name). Time: same as TransposeSMatrix.
    bool Transmat(const RLSMatrix& M);

    // 快速转置（课件算法名）/ Fast transpose (lecture algorithm name). Time: O(n+t+m).
    bool FastTransmat(const RLSMatrix& M);


};

}  // namespace dscpp

// 模板定义必须可见 / Template definitions must be visible to callers.
#include "../src/row_logical_sparse_matrix.cpp"

#endif  // DSCPP_ROW_LOGICAL_SPARSE_MATRIX_H

// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_TRIPLE_SPARSE_MATRIX_H_IMPL
#define DSCPP_TRIPLE_SPARSE_MATRIX_H_IMPL

#include "../include/triple_sparse_matrix.h"

#include <memory>
#include <limits>
#include <utility>
#include <cstdint>
#include <stdexcept>
#include <climits>

namespace dscpp {

// 释放稀疏矩阵 / Release sparse matrix. Time: O(t + m + n).
template <typename T>
TSMatrix<T>::~TSMatrix() {
    DestroySMatrix();
}

// 销毁稀疏矩阵 / Destroy sparse matrix. Time: O(t + m + n).
template <typename T>
void TSMatrix<T>::DestroySMatrix() noexcept {
    delete[] data.data;
    data = {};
}

// 交换存储所有权 / Swap storage ownership. Time: O(1).
template <typename T>
void TSMatrix<T>::Swap(TSMatrix& other) noexcept {
    std::swap(data, other.data);
}

// 初始化空矩阵（仅用于空对象）/ Initialize an empty matrix. Time: O(m + n).
template <typename T>
bool TSMatrix<T>::Initialize(int rows, int cols) {
    if (rows <= 0 || cols <= 0 || rows == INT_MAX || cols == INT_MAX) {
        return false;
    }
    data.mu = rows;
    data.nu = cols;
    return true;
}

// 检查矩阵下标（从1开始）/ Validate matrix indices (1-based). Time: O(1).
template <typename T>
bool TSMatrix<T>::Valid(int i, int j) const noexcept {
    return i >= 1 && i <= data.mu && j >= 1 && j <= data.nu;
}

// 扩大三元组容量 / Grow triple storage. Time: O(t).
template <typename T>
void TSMatrix<T>::Reserve(int required) {
    if (required <= data.capacity) {
        return;
    }
    int capacity = data.capacity == 0 ? 8 : data.capacity;
    while (capacity < required) {
        if (capacity > (INT_MAX - 1) / 2) {
            capacity = INT_MAX - 1;
        }
        else {
            capacity *= 2;
        }
    }
    std::unique_ptr<Triple<T>[]> elem(new Triple<T>[static_cast<std::size_t>(capacity) + 1]);
    for (int p = 1; p <= data.tu; p ++) {
        elem[p] = data.data[p];
    }
    delete[] data.data;
    data.data = elem.release();
    data.capacity = capacity;
}

// 二分定位三元组 / Locate a triple by binary search. Time: O(log(t+1)).
template <typename T>
int TSMatrix<T>::LowerBound(int i, int j) const noexcept {
    int left = 1;
    int right = data.tu + 1;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (data.data[mid].i < i || (data.data[mid].i == i && data.data[mid].j < j)) {
            left = mid + 1;
        }
        else {
            right = mid;
        }
    }
    return left;
}

// 按行序追加非零元 / Append a nonzero entry in row-major order. Amortized time: O(1).
template <typename T>
void TSMatrix<T>::Append(int i, int j, const T& value) {
    if (data.tu == INT_MAX - 1) {
        throw std::length_error("Sparse matrix nonzero count overflow");
    }
    Reserve(data.tu + 1);
    data.data[data.tu + 1] = {i, j, value};
    data.tu ++;
}

// 取得行首游标 / Get row cursor. Time: O(log(t+1)).
template <typename T>
typename TSMatrix<T>::Cursor TSMatrix<T>::Begin(int row) const noexcept {
    return LowerBound(row, 1);
}

// 判断游标是否在当前行 / Check row cursor. Time: O(1).
template <typename T>
bool TSMatrix<T>::Has(Cursor p, int row) const noexcept {
    return p <= data.tu && data.data[p].i == row;
}

// 读取游标列号 / Read cursor column. Time: O(1).
template <typename T>
int TSMatrix<T>::Column(Cursor p) const noexcept {
    return data.data[p].j;
}

// 读取游标元素 / Read cursor element. Time: O(1).
template <typename T>
const T& TSMatrix<T>::Element(Cursor p) const noexcept {
    return data.data[p].e;
}

// 移动游标 / Advance cursor. Time: O(1).
template <typename T>
void TSMatrix<T>::Advance(Cursor& p) const noexcept {
    p ++;
}

// 建立稀疏矩阵（重复坐标以最后一次为准）/ Create sparse matrix (last duplicate wins). Time: O(m+n+k*(m+k+1)).
template <typename T>
bool TSMatrix<T>::CreateSMatrix(int rows, int cols, const Triple<T>* entries, int count) {
    if (count < 0 || (count > 0 && entries == nullptr)) {
        return false;
    }
    TSMatrix result;
    if (!result.Initialize(rows, cols)) {
        return false;
    }
    for (int p = 0; p < count; p ++) {
        if (!result.Assign(entries[p].i, entries[p].j, entries[p].e)) {
            return false;
        }
    }
    Swap(result);
    return true;
}

// 读取矩阵元素（缺省为零）/ Read matrix entry (zero if absent). Time: O(log(t+1)).
template <typename T>
bool TSMatrix<T>::Value(int i, int j, T& value) const {
    if (!Valid(i, j)) {
        return false;
    }
    int p = LowerBound(i, j);
    value = p <= data.tu && data.data[p].i == i && data.data[p].j == j ? data.data[p].e : T{};
    return true;
}

// 赋值、插入或删除零元 / Assign, insert or remove a zero entry. Time: O(t+1) worst case.
template <typename T>
bool TSMatrix<T>::Assign(int i, int j, const T& value) {
    if (!Valid(i, j)) {
        return false;
    }
    T saved = value;
    int p = LowerBound(i, j);
    bool exists = p <= data.tu && data.data[p].i == i && data.data[p].j == j;
    if (exists) {
        if (saved == T{}) {
            for (int k = p; k < data.tu; k ++) {
                data.data[k] = data.data[k + 1];
            }
            data.tu --;
        }
        else {
            data.data[p].e = saved;
            return true;
        }
    }
    else {
        if (saved == T{}) {
            return true;
        }
        if (data.tu == INT_MAX - 1) {
            return false;
        }
        Reserve(data.tu + 1);
        for (int k = data.tu; k >= p; k --) {
            data.data[k + 1] = data.data[k];
        }
        data.data[p] = {i, j, saved};
        data.tu ++;
    }
    return true;
}

// 获取行数 / Get row count. Time: O(1).
template <typename T>
int TSMatrix<T>::Rows() const noexcept {
    return data.mu;
}

// 获取列数 / Get column count. Time: O(1).
template <typename T>
int TSMatrix<T>::Cols() const noexcept {
    return data.nu;
}

// 获取非零元个数 / Get nonzero count. Time: O(1).
template <typename T>
int TSMatrix<T>::NonZeroCount() const noexcept {
    return data.tu;
}

// 复制矩阵 / Copy matrix. Time: O(m+t+1).
template <typename T>
bool TSMatrix<T>::CopySMatrix(const TSMatrix& M) {
    if (this == &M) {
        return true;
    }
    if (M.data.mu == 0) {
        DestroySMatrix();
        return true;
    }
    TSMatrix result;
    result.Initialize(M.data.mu, M.data.nu);
    result.Reserve(M.data.tu);
    for (int p = 1; p <= M.data.tu; p ++) {
        result.Append(M.data.data[p].i, M.data.data[p].j, M.data.data[p].e);
    }
    Swap(result);
    return true;
}

// 按矩阵形式输出到指定流 / Write the dense matrix to a stream. Time: O(m*n + m*log(t+1)).
template <typename T>
void TSMatrix<T>::PrintSMatrix(std::ostream& out) const {
    for (int i = 1; i <= data.mu; i ++) {
        Cursor p = Begin(i);
        for (int j = 1; j <= data.nu; j ++) {
            if (j > 1) {
                out << ' ';
            }
            if (Has(p, i) && Column(p) == j) {
                out << Element(p);
                Advance(p);
            }
            else {
                out << T{};
            }
        }
        out << '\n';
    }
}

// 按行归并两个矩阵 / Merge two matrices row by row. Time: O(m*log(t+1)+t+u+result insertion costs).
template <typename T>
bool TSMatrix<T>::Combine(const TSMatrix& M, const TSMatrix& N, bool subtract) {
    if (M.data.mu == 0 || M.data.mu != N.data.mu || M.data.nu != N.data.nu) {
        return false;
    }
    TSMatrix result;
    result.Initialize(M.data.mu, M.data.nu);
    for (int i = 1; i <= M.data.mu; i ++) {
        Cursor p = M.Begin(i);
        Cursor q = N.Begin(i);
        while (M.Has(p, i) || N.Has(q, i)) {
            int col;
            T value{};
            if (!N.Has(q, i) || (M.Has(p, i) && M.Column(p) < N.Column(q))) {
                col = M.Column(p);
                value = M.Element(p);
                M.Advance(p);
            }
            else if (!M.Has(p, i) || N.Column(q) < M.Column(p)) {
                col = N.Column(q);
                value = subtract ? T{} - N.Element(q) : N.Element(q);
                N.Advance(q);
            }
            else {
                col = M.Column(p);
                value = subtract ? M.Element(p) - N.Element(q) : M.Element(p) + N.Element(q);
                M.Advance(p);
                N.Advance(q);
            }
            if (!(value == T{})) {
                result.Append(i, col, value);
            }
        }
    }
    Swap(result);
    return true;
}

// 矩阵相加 / Add matrices. Time: same as Combine.
template <typename T>
bool TSMatrix<T>::AddSMatrix(const TSMatrix& M, const TSMatrix& N) {
    return Combine(M, N, false);
}

// 矩阵相减 / Subtract matrices. Time: same as Combine.
template <typename T>
bool TSMatrix<T>::SubSMatrix(const TSMatrix& M, const TSMatrix& N) {
    return Combine(M, N, true);
}

// 逐行累加非零乘积 / Multiply using row accumulators. Time: O(m*n + (m+t)*log(u+1) + P + result insertion costs).
template <typename T>
bool TSMatrix<T>::MultSMatrix(const TSMatrix& M, const TSMatrix& N) {
    if (M.data.mu == 0 || N.data.mu == 0 || M.data.nu != N.data.mu) {
        return false;
    }
    TSMatrix result;
    result.Initialize(M.data.mu, N.data.nu);
    std::unique_ptr<T[]> ctemp(new T[static_cast<std::size_t>(N.data.nu) + 1]{});
    for (int i = 1; i <= M.data.mu; i ++) {
        for (int j = 1; j <= N.data.nu; j ++) {
            ctemp[j] = T{};
        }
        for (Cursor p = M.Begin(i); M.Has(p, i); M.Advance(p)) {
            int row = M.Column(p);
            for (Cursor q = N.Begin(row); N.Has(q, row); N.Advance(q)) {
                int col = N.Column(q);
                ctemp[col] = ctemp[col] + M.Element(p) * N.Element(q);
            }
        }
        for (int j = 1; j <= N.data.nu; j ++) {
            if (!(ctemp[j] == T{})) {
                result.Append(i, j, ctemp[j]);
            }
        }
    }
    Swap(result);
    return true;
}

// 普通转置 / Transpose matrix. Time: O(n*(t+1)+m).
template <typename T>
bool TSMatrix<T>::TransposeSMatrix(const TSMatrix& M) {
    if (M.data.mu == 0) {
        return false;
    }
    TSMatrix result;
    result.Initialize(M.data.nu, M.data.mu);
    for (int j = 1; j <= M.data.nu; j ++) {
        for (int p = 1; p <= M.data.tu; p ++) {
            if (M.data.data[p].j == j) {
                result.Append(j, M.data.data[p].i, M.data.data[p].e);
            }
        }
    }
    Swap(result);
    return true;
}

// 转置（课件ADT名称）/ Transpose (lecture ADT name). Time: same as TransposeSMatrix.
template <typename T>
bool TSMatrix<T>::TransSMatrix(const TSMatrix& M) {
    return TransposeSMatrix(M);
}

// 快速转置（num、cpot）/ Fast transpose using column counts and offsets. Time: O(n+t+m) including old storage release.
template <typename T>
bool TSMatrix<T>::FastTransposeSMatrix(const TSMatrix& M) {
    if (M.data.mu == 0) {
        return false;
    }
    TSMatrix result;
    result.Initialize(M.data.nu, M.data.mu);
    result.Reserve(M.data.tu);
    std::unique_ptr<int[]> num(new int[static_cast<std::size_t>(M.data.nu) + 1]{});
    std::unique_ptr<int[]> cpot(new int[static_cast<std::size_t>(M.data.nu) + 1]{});
    for (int p = 1; p <= M.data.tu; p ++) {
        num[M.data.data[p].j] ++;
    }
    cpot[1] = 1;
    for (int col = 2; col <= M.data.nu; col ++) {
        cpot[col] = cpot[col - 1] + num[col - 1];
    }
    for (int p = 1; p <= M.data.tu; p ++) {
        const Triple<T>& entry = M.data.data[p];
        int q = cpot[entry.j] ++;
        result.data.data[q] = {entry.j, entry.i, entry.e};
    }
    result.data.tu = M.data.tu;
    Swap(result);
    return true;
}

// 普通转置（课件算法名）/ Ordinary transpose (lecture algorithm name). Time: same as TransposeSMatrix.
template <typename T>
bool TSMatrix<T>::Transmat(const TSMatrix& M) {
    return TransposeSMatrix(M);
}

// 快速转置（课件算法名）/ Fast transpose (lecture algorithm name). Time: O(n+t+m).
template <typename T>
bool TSMatrix<T>::FastTransmat(const TSMatrix& M) {
    return FastTransposeSMatrix(M);
}


}  // namespace dscpp

#endif  // DSCPP_TRIPLE_SPARSE_MATRIX_H_IMPL

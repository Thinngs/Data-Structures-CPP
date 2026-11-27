// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_CROSS_LIST_SPARSE_MATRIX_H_IMPL
#define DSCPP_CROSS_LIST_SPARSE_MATRIX_H_IMPL

#include "../include/cross_list_sparse_matrix.h"

#include <memory>
#include <limits>
#include <utility>
#include <cstdint>
#include <stdexcept>
#include <climits>

namespace dscpp {

// 释放稀疏矩阵 / Release sparse matrix. Time: O(t + m + n).
template <typename T>
CrossList<T>::~CrossList() {
    DestroySMatrix();
}

// 销毁稀疏矩阵 / Destroy sparse matrix. Time: O(t + m + n).
template <typename T>
void CrossList<T>::DestroySMatrix() noexcept {
    for (int i = 1; i <= data.mu; i ++) {
        OLNode<T>* p = data.rhead[i];
        while (p != nullptr) {
            OLNode<T>* next = p -> right;
            delete p;
            p = next;
        }
    }
    delete[] data.rhead;
    delete[] data.chead;
    data = {};
}

// 交换存储所有权 / Swap storage ownership. Time: O(1).
template <typename T>
void CrossList<T>::Swap(CrossList& other) noexcept {
    std::swap(data, other.data);
}

// 初始化空矩阵（仅用于空对象）/ Initialize an empty matrix. Time: O(m + n).
template <typename T>
bool CrossList<T>::Initialize(int rows, int cols) {
    if (rows <= 0 || cols <= 0 || rows == INT_MAX || cols == INT_MAX) {
        return false;
    }
    std::unique_ptr<OLNode<T>*[]> rhead(new OLNode<T>*[static_cast<std::size_t>(rows) + 1]{});
    std::unique_ptr<OLNode<T>*[]> chead(new OLNode<T>*[static_cast<std::size_t>(cols) + 1]{});
    data.rhead = rhead.release();
    data.chead = chead.release();
    data.mu = rows;
    data.nu = cols;
    return true;
}

// 检查矩阵下标（从1开始）/ Validate matrix indices (1-based). Time: O(1).
template <typename T>
bool CrossList<T>::Valid(int i, int j) const noexcept {
    return i >= 1 && i <= data.mu && j >= 1 && j <= data.nu;
}

// 取得行首游标 / Get row cursor. Time: O(1).
template <typename T>
typename CrossList<T>::Cursor CrossList<T>::Begin(int row) const noexcept {
    return data.rhead[row];
}

// 判断游标是否有效 / Check row cursor. Time: O(1).
template <typename T>
bool CrossList<T>::Has(Cursor p, int /*row*/) const noexcept {
    return p != nullptr;
}

// 读取游标列号 / Read cursor column. Time: O(1).
template <typename T>
int CrossList<T>::Column(Cursor p) const noexcept {
    return p -> j;
}

// 读取游标元素 / Read cursor element. Time: O(1).
template <typename T>
const T& CrossList<T>::Element(Cursor p) const noexcept {
    return p -> e;
}

// 移动游标 / Advance cursor. Time: O(1).
template <typename T>
void CrossList<T>::Advance(Cursor& p) const noexcept {
    p = p -> right;
}

// 插入非零元 / Insert a nonzero entry. Time: O(t+1) worst case.
template <typename T>
void CrossList<T>::Append(int i, int j, const T& value) {
    if (!Assign(i, j, value)) {
        throw std::length_error("Sparse matrix nonzero count overflow");
    }
}

// 建立稀疏矩阵（重复坐标以最后一次为准）/ Create sparse matrix (last duplicate wins). Time: O(m+n+k*(m+k+1)).
template <typename T>
bool CrossList<T>::CreateSMatrix(int rows, int cols, const Triple<T>* entries, int count) {
    if (count < 0 || (count > 0 && entries == nullptr)) {
        return false;
    }
    CrossList result;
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

// 读取矩阵元素（缺省为零）/ Read matrix entry (zero if absent). Time: O(t+1) worst case.
template <typename T>
bool CrossList<T>::Value(int i, int j, T& value) const {
    if (!Valid(i, j)) {
        return false;
    }
    Cursor p = Begin(i);
    while (p != nullptr && p -> j < j) {
        p = p -> right;
    }
    value = p != nullptr && p -> j == j ? p -> e : T{};
    return true;
}

// 赋值、插入或删除零元 / Assign, insert or remove a zero entry. Time: O(t+1) worst case.
template <typename T>
bool CrossList<T>::Assign(int i, int j, const T& value) {
    if (!Valid(i, j)) {
        return false;
    }
    OLNode<T>** link = &data.rhead[i];
    while (*link != nullptr && (*link) -> j < j) {
        link = &(*link) -> right;
    }
    bool exists = *link != nullptr && (*link) -> j == j;
    if (exists && !(value == T{})) {
        (*link) -> e = value;
        return true;
    }
    if (!exists && value == T{}) {
        return true;
    }
    OLNode<T>** column = &data.chead[j];
    while (*column != nullptr && (*column) -> i < i) {
        column = &(*column) -> down;
    }
    if (exists) {
        OLNode<T>* p = *link;
        *link = p -> right;
        *column = p -> down;
        delete p;
        data.tu --;
        return true;
    }
    if (data.tu == INT_MAX - 1) {
        return false;
    }
    OLNode<T>* p = new OLNode<T>{i, j, value, *link, *column};
    *link = p;
    *column = p;
    data.tu ++;
    return true;
}

// 获取行数 / Get row count. Time: O(1).
template <typename T>
int CrossList<T>::Rows() const noexcept {
    return data.mu;
}

// 获取列数 / Get column count. Time: O(1).
template <typename T>
int CrossList<T>::Cols() const noexcept {
    return data.nu;
}

// 获取非零元个数 / Get nonzero count. Time: O(1).
template <typename T>
int CrossList<T>::NonZeroCount() const noexcept {
    return data.tu;
}

// 复制矩阵 / Copy matrix. Time: O(m+n+t²+1) worst case.
template <typename T>
bool CrossList<T>::CopySMatrix(const CrossList& M) {
    if (this == &M) {
        return true;
    }
    if (M.data.mu == 0) {
        DestroySMatrix();
        return true;
    }
    CrossList result;
    result.Initialize(M.data.mu, M.data.nu);
    for (int i = 1; i <= M.data.mu; i ++) {
        for (Cursor p = M.Begin(i); M.Has(p, i); M.Advance(p)) {
            result.Append(i, M.Column(p), M.Element(p));
        }
    }
    Swap(result);
    return true;
}

// 按矩阵形式输出到指定流 / Write the dense matrix to a stream. Time: O(m*n + m*log(t+1)).
template <typename T>
void CrossList<T>::PrintSMatrix(std::ostream& out) const {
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
bool CrossList<T>::Combine(const CrossList& M, const CrossList& N, bool subtract) {
    if (M.data.mu == 0 || M.data.mu != N.data.mu || M.data.nu != N.data.nu) {
        return false;
    }
    CrossList result;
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
bool CrossList<T>::AddSMatrix(const CrossList& M, const CrossList& N) {
    return Combine(M, N, false);
}

// 矩阵相减 / Subtract matrices. Time: same as Combine.
template <typename T>
bool CrossList<T>::SubSMatrix(const CrossList& M, const CrossList& N) {
    return Combine(M, N, true);
}

// 逐行累加非零乘积 / Multiply using row accumulators. Time: O(m*n + (m+t)*log(u+1) + P + result insertion costs).
template <typename T>
bool CrossList<T>::MultSMatrix(const CrossList& M, const CrossList& N) {
    if (M.data.mu == 0 || N.data.mu == 0 || M.data.nu != N.data.mu) {
        return false;
    }
    CrossList result;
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

// 普通转置 / Transpose matrix. Time: O(m+n+t²+1) worst case.
template <typename T>
bool CrossList<T>::TransposeSMatrix(const CrossList& M) {
    if (M.data.mu == 0) {
        return false;
    }
    CrossList result;
    result.Initialize(M.data.nu, M.data.mu);
    for (int j = 1; j <= M.data.nu; j ++) {
        for (const OLNode<T>* p = M.data.chead[j]; p != nullptr; p = p -> down) {
            result.Append(j, p -> i, p -> e);
        }
    }
    Swap(result);
    return true;
}

// 转置（课件ADT名称）/ Transpose (lecture ADT name). Time: same as TransposeSMatrix.
template <typename T>
bool CrossList<T>::TransSMatrix(const CrossList& M) {
    return TransposeSMatrix(M);
}


}  // namespace dscpp

#endif  // DSCPP_CROSS_LIST_SPARSE_MATRIX_H_IMPL

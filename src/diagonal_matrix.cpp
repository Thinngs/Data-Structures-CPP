// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_DIAGONAL_MATRIX_H_IMPL
#define DSCPP_DIAGONAL_MATRIX_H_IMPL

#include "../include/diagonal_matrix.h"

#include <memory>
#include <limits>
#include <utility>
#include <cstdint>
#include <stdexcept>

namespace dscpp {

// 释放矩阵 / Release matrix. Time: O(s).
template <typename T>
DiagonalMatrix<T>::~DiagonalMatrix() {
    DestroyMatrix();
}

// 销毁矩阵 / Destroy matrix. Time: O(s).
template <typename T>
void DiagonalMatrix<T>::DestroyMatrix() noexcept {
    delete[] data.elem;
    data = {};
}

// 初始化压缩矩阵 / Initialize packed matrix. Time: O(s).
template <typename T>
bool DiagonalMatrix<T>::InitMatrix(int n, int bandwidth) {
    if (n <= 0 || bandwidth < 0 || bandwidth >= n) {
        return false;
    }
    std::uint64_t count = static_cast<std::uint64_t>(n) * (2ULL * bandwidth + 1) - static_cast<std::uint64_t>(bandwidth) * (bandwidth + 1ULL);
    if (count > std::numeric_limits<std::size_t>::max() / sizeof(T)) {
        return false;
    }
    std::unique_ptr<T[]> elem(new T[static_cast<std::size_t>(count)]{});
    DestroyMatrix();
    data = {elem.release(), n, static_cast<std::size_t>(count), bandwidth};
    return true;
}

// 检查矩阵下标 / Validate matrix indices. Time: O(1).
template <typename T>
bool DiagonalMatrix<T>::Valid(int i, int j) const noexcept {
    return i >= 0 && j >= 0 && i < data.n && j < data.n;
}

// 计算压缩下标（内部合法下标）/ Map valid indices to storage. Time: O(1).
template <typename T>
std::size_t DiagonalMatrix<T>::Locate(int i, int j) const noexcept {
    int b = data.bandwidth;
    if (i - j > b || j - i > b) {
        return data.count;
    }
    // 扣除每行两端不存在的带内位置 / Subtract missing band positions at the boundaries.
    std::uint64_t k = i < b ? i : b;
    std::uint64_t q = i > data.n - b ? i - (data.n - b) : 0;
    std::uint64_t left = k * (2ULL * b - k + 1) / 2;
    std::uint64_t right = q * (q + 1) / 2;
    int first = i > b ? i - b : 0;
    return static_cast<std::size_t>(static_cast<std::uint64_t>(i) * (2ULL * b + 1) - left - right + j - first);
}

// 读取矩阵元素 / Read matrix element. Time: O(1).
template <typename T>
bool DiagonalMatrix<T>::Value(int i, int j, T& value) const {
    if (!Valid(i, j)) {
        return false;
    }
    std::size_t offset = Locate(i, j);
    value = offset == data.count ? T{} : data.elem[offset];
    return true;
}

// 修改矩阵元素 / Assign matrix element. Time: O(1).
template <typename T>
bool DiagonalMatrix<T>::Assign(int i, int j, const T& value) {
    if (!Valid(i, j)) {
        return false;
    }
    std::size_t offset = Locate(i, j);
    if (offset == data.count) {
        return value == T{};
    }
    data.elem[offset] = value;
    return true;
}

// 获取矩阵阶数 / Get matrix order. Time: O(1).
template <typename T>
int DiagonalMatrix<T>::Order() const noexcept {
    return data.n;
}

// 获取压缩存储元素数 / Get packed element count. Time: O(1).
template <typename T>
std::size_t DiagonalMatrix<T>::StorageSize() const noexcept {
    return data.count;
}


}  // namespace dscpp

#endif  // DSCPP_DIAGONAL_MATRIX_H_IMPL

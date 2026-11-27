// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_TRIANGULAR_MATRIX_H_IMPL
#define DSCPP_TRIANGULAR_MATRIX_H_IMPL

#include "../include/triangular_matrix.h"

#include <memory>
#include <limits>
#include <utility>
#include <cstdint>
#include <stdexcept>

namespace dscpp {

// 释放矩阵 / Release matrix. Time: O(s).
template <typename T>
TriangularMatrix<T>::~TriangularMatrix() {
    DestroyMatrix();
}

// 销毁矩阵 / Destroy matrix. Time: O(s).
template <typename T>
void TriangularMatrix<T>::DestroyMatrix() noexcept {
    delete[] data.elem;
    data = {};
}

// 初始化压缩矩阵 / Initialize packed matrix. Time: O(s).
template <typename T>
bool TriangularMatrix<T>::InitMatrix(int n, bool lower, const T& constant) {
    if (n <= 0) {
        return false;
    }
    std::uint64_t count = static_cast<std::uint64_t>(n) * (static_cast<std::uint64_t>(n) + 1) / 2 + 1;
    if (count > std::numeric_limits<std::size_t>::max() / sizeof(T)) {
        return false;
    }
    std::unique_ptr<T[]> elem(new T[static_cast<std::size_t>(count)]{});
    elem[count - 1] = constant;
    DestroyMatrix();
    data = {elem.release(), n, static_cast<std::size_t>(count), lower};
    return true;
}

// 检查矩阵下标 / Validate matrix indices. Time: O(1).
template <typename T>
bool TriangularMatrix<T>::Valid(int i, int j) const noexcept {
    return i >= 0 && j >= 0 && i < data.n && j < data.n;
}

// 计算压缩下标（内部合法下标）/ Map valid indices to storage. Time: O(1).
template <typename T>
std::size_t TriangularMatrix<T>::Locate(int i, int j) const noexcept {
    if (data.lower) {
        if (i < j) {
            return data.count - 1;
        }
        return static_cast<std::size_t>(static_cast<std::uint64_t>(i) * (i + 1ULL) / 2 + j);
    }
    if (i > j) {
        return data.count - 1;
    }
    return static_cast<std::size_t>(static_cast<std::uint64_t>(i) * data.n - static_cast<std::uint64_t>(i) * (i == 0 ? 0 : i - 1) / 2 + j - i);
}

// 读取矩阵元素 / Read matrix element. Time: O(1).
template <typename T>
bool TriangularMatrix<T>::Value(int i, int j, T& value) const {
    if (!Valid(i, j)) {
        return false;
    }
    std::size_t offset = Locate(i, j);
    value = data.elem[offset];
    return true;
}

// 修改矩阵元素 / Assign matrix element. Time: O(1).
template <typename T>
bool TriangularMatrix<T>::Assign(int i, int j, const T& value) {
    if (!Valid(i, j)) {
        return false;
    }
    std::size_t offset = Locate(i, j);
    if (offset == data.count - 1) {
        return value == data.elem[offset];
    }
    data.elem[offset] = value;
    return true;
}

// 获取矩阵阶数 / Get matrix order. Time: O(1).
template <typename T>
int TriangularMatrix<T>::Order() const noexcept {
    return data.n;
}

// 获取压缩存储元素数 / Get packed element count. Time: O(1).
template <typename T>
std::size_t TriangularMatrix<T>::StorageSize() const noexcept {
    return data.count;
}


}  // namespace dscpp

#endif  // DSCPP_TRIANGULAR_MATRIX_H_IMPL

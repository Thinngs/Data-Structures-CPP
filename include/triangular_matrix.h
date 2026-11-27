// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_TRIANGULAR_MATRIX_H
#define DSCPP_TRIANGULAR_MATRIX_H

#include <cstddef>

namespace dscpp {

// 压缩矩阵存储结构 / Packed matrix storage structure.
template <typename T>
struct TriangularMatrixData {
    T* elem = nullptr;
    int n = 0;
    std::size_t count = 0;
    bool lower = true;
};

template <typename T>
class TriangularMatrix {
private:
    TriangularMatrixData<T> data;

    // 检查矩阵下标 / Validate matrix indices. Time: O(1).
    bool Valid(int i, int j) const noexcept;

    // 计算压缩下标（内部合法下标）/ Map valid indices to storage. Time: O(1).
    std::size_t Locate(int i, int j) const noexcept;


public:
    // 创建空结构 / Create an empty structure. Time: O(1).
    TriangularMatrix() = default;

    TriangularMatrix(const TriangularMatrix&) = delete;
    TriangularMatrix& operator=(const TriangularMatrix&) = delete;

    // 释放矩阵 / Release matrix. Time: O(s).
    ~TriangularMatrix();

    // 销毁矩阵 / Destroy matrix. Time: O(s).
    void DestroyMatrix() noexcept;

    // 初始化压缩矩阵 / Initialize packed matrix. Time: O(s).
    bool InitMatrix(int n, bool lower = true, const T& constant = T{});

    // 读取矩阵元素 / Read matrix element. Time: O(1).
    bool Value(int i, int j, T& value) const;

    // 修改矩阵元素 / Assign matrix element. Time: O(1).
    bool Assign(int i, int j, const T& value);

    // 获取矩阵阶数 / Get matrix order. Time: O(1).
    int Order() const noexcept;

    // 获取压缩存储元素数 / Get packed element count. Time: O(1).
    std::size_t StorageSize() const noexcept;


};

}  // namespace dscpp

// 模板定义必须可见 / Template definitions must be visible to callers.
#include "../src/triangular_matrix.cpp"

#endif  // DSCPP_TRIANGULAR_MATRIX_H

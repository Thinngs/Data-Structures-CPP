// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_ARRAY_H
#define DSCPP_ARRAY_H

#include <cstddef>
#include <initializer_list>

namespace dscpp {

// 数组顺序存储结构 / Sequential array storage structure.
template <typename T>
struct ArrayData {
    T* base = nullptr;
    int dim = 0;
    int* bounds = nullptr;
    std::size_t* constants = nullptr;
    std::size_t total = 0;
    bool rowMajor = true;
};

template <typename T>
class Array {
private:
    ArrayData<T> data;

    // 计算存储偏移 / Compute storage offset. Time: O(d).
    bool Locate(std::initializer_list<int> indices, std::size_t& offset) const noexcept;


public:
    // 创建空结构 / Create an empty structure. Time: O(1).
    Array() = default;

    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;

    // 释放数组 / Release array. Time: O(N).
    ~Array();

    // 销毁数组 / Destroy array. Time: O(N).
    void DestroyArray() noexcept;

    // 初始化数组 / Initialize array. Time: O(N+d).
    bool InitArray(int dim, const int* bounds, bool rowMajor = true);

    // 通过维界列表初始化 / Initialize from a bounds list. Time: O(N+d).
    bool InitArray(std::initializer_list<int> bounds, bool rowMajor = true);

    // 读取数组元素 / Read array element. Time: O(d).
    bool Value(T& value, std::initializer_list<int> indices) const;

    // 修改数组元素 / Assign array element. Time: O(d).
    bool Assign(const T& value, std::initializer_list<int> indices);

    // 获取维数 / Get dimension. Time: O(1).
    int Dimension() const noexcept;

    // 获取元素数 / Get element count. Time: O(1).
    std::size_t Size() const noexcept;

    // 获取指定维界（从0开始）/ Read a dimension bound (0-based). Time: O(1).
    bool Bound(int dim, int& value) const noexcept;


};

}  // namespace dscpp

// 模板定义必须可见 / Template definitions must be visible to callers.
#include "../src/array.cpp"

#endif  // DSCPP_ARRAY_H

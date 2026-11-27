// SPDX-FileCopyrightText: 2026 Eidric
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef DSCPP_ARRAY_H_IMPL
#define DSCPP_ARRAY_H_IMPL

#include "../include/array.h"

#include <memory>
#include <limits>
#include <utility>
#include <cstdint>
#include <stdexcept>

namespace dscpp {

// 释放数组 / Release array. Time: O(N).
template <typename T>
Array<T>::~Array() {
    DestroyArray();
}

// 销毁数组 / Destroy array. Time: O(N).
template <typename T>
void Array<T>::DestroyArray() noexcept {
    delete[] data.base;
    delete[] data.bounds;
    delete[] data.constants;
    data = {};
}

// 初始化数组 / Initialize array. Time: O(N+d).
template <typename T>
bool Array<T>::InitArray(int dim, const int* bounds, bool rowMajor) {
    if (dim < 1 || dim > 8 || bounds == nullptr) {
        return false;
    }
    std::unique_ptr<int[]> newBounds(new int[dim]);
    std::unique_ptr<std::size_t[]> constants(new std::size_t[dim]);
    std::size_t total = 1;
    for (int k = 0; k < dim; k ++) {
        int i = rowMajor ? dim - 1 - k : k;
        if (bounds[i] <= 0 || total > std::numeric_limits<std::size_t>::max() / sizeof(T) / static_cast<std::size_t>(bounds[i])) {
            return false;
        }
        newBounds[i] = bounds[i];
        constants[i] = total;
        total *= static_cast<std::size_t>(bounds[i]);
    }
    std::unique_ptr<T[]> base(new T[total]{});
    DestroyArray();
    data = {base.release(), dim, newBounds.release(), constants.release(), total, rowMajor};
    return true;
}

// 通过维界列表初始化 / Initialize from a bounds list. Time: O(N+d).
template <typename T>
bool Array<T>::InitArray(std::initializer_list<int> bounds, bool rowMajor) {
    if (bounds.size() > 8) {
        return false;
    }
    return InitArray(static_cast<int>(bounds.size()), bounds.begin(), rowMajor);
}

// 计算存储偏移 / Compute storage offset. Time: O(d).
template <typename T>
bool Array<T>::Locate(std::initializer_list<int> indices, std::size_t& offset) const noexcept {
    if (data.base == nullptr || indices.size() != static_cast<std::size_t>(data.dim)) {
        return false;
    }
    std::size_t result = 0;
    int i = 0;
    for (int index : indices) {
        if (index < 0 || index >= data.bounds[i]) {
            return false;
        }
        result += static_cast<std::size_t>(index) * data.constants[i];
        i ++;
    }
    offset = result;
    return true;
}

// 读取数组元素 / Read array element. Time: O(d).
template <typename T>
bool Array<T>::Value(T& value, std::initializer_list<int> indices) const {
    std::size_t offset = 0;
    if (!Locate(indices, offset)) {
        return false;
    }
    value = data.base[offset];
    return true;
}

// 修改数组元素 / Assign array element. Time: O(d).
template <typename T>
bool Array<T>::Assign(const T& value, std::initializer_list<int> indices) {
    std::size_t offset = 0;
    if (!Locate(indices, offset)) {
        return false;
    }
    data.base[offset] = value;
    return true;
}

// 获取维数 / Get dimension. Time: O(1).
template <typename T>
int Array<T>::Dimension() const noexcept {
    return data.dim;
}

// 获取元素数 / Get element count. Time: O(1).
template <typename T>
std::size_t Array<T>::Size() const noexcept {
    return data.total;
}

// 获取指定维界（从0开始）/ Read a dimension bound (0-based). Time: O(1).
template <typename T>
bool Array<T>::Bound(int dim, int& value) const noexcept {
    if (dim < 0 || dim >= data.dim) {
        return false;
    }
    value = data.bounds[dim];
    return true;
}


}  // namespace dscpp

#endif  // DSCPP_ARRAY_H_IMPL

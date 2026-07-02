#pragma once

template <typename T>
inline bool test_bit(T data, int position) {
    T mask = 1 << position;
    return (data & mask) != 0;
}

template <typename T>
inline T bit_set(T data, int position) {
    T mask = 1 << position;
    data |= mask;
    return data;
}

template <typename T>
inline T bit_reset(T data, int position) {
    T mask = 1 << position;
    data &= ~mask;
    return data;
}

template <typename T>
inline T bit_get_val(T data, int position) {
    T mask = 1 << position;
    return (data & mask) ? 1 : 0;
}

template <typename T>
inline int bit_count(T data, int total_bits) {
    int count = 0;
    for (int i = 0; i < total_bits; i++) {
        if (test_bit(data, i)) count++;
    }
    return count;
}

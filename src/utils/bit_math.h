#ifndef BIT_MATH
#define BIT_MATH

/// @brief Rotate bits of `a` to the left by `k` positions, where a is `w` bits
/// wide.
/// @param a Integer to rotate
/// @param w Width of the integer in bits
/// @param k Number of positions to rotate
/// @return
int rotl(int a, int w, int k);

/// @brief Counts the number of set bits in an integer.
/// @param a Integer to count bits in
/// @return Number of set bits
int popcount(int a);

#endif

#ifndef MATH_H
#define MATH_H


/// @brief Linear interpolation remapping.
/// @param value Value to remap
/// @param a Source domain lower bound
/// @param b Source domian upper bound
/// @param c Dest codomain lower bound
/// @param d Dest codomain upper bound
/// @return Remapped value
float remap(float value, float a, float b, float c, float d);

#endif
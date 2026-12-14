# 0x1408B79D0 (lane 8, 2r-l8q4)

vector::_Change_array with trivially destructible elements. As a free function with a local for the old pointer, MSVC
scheduled the first imul before the pBegin store (7 bytes off); written as a member function with references to the
three pointers (the STL shape) and an inline deallocate(p, n), it is EQUAL.

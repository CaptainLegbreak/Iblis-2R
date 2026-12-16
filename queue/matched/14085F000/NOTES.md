# 0x14085F000 (lane 8, 2r-l8q4)

A destructor with an empty body: members destroyed in reverse (an array of four 8-byte members at 0x1500, two of the
same type at 0x1438 and 0x1388, one at 0x530), then two flags at 0x4D8 and 0x268 whose inline destructors clear a
bool. The compiler reuses edi, zero after the array loop, for both byte stores. EQUAL first try.

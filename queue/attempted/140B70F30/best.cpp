#include <string.h>

// Compares two 9-byte keys.
inline int Compare_140B70F30(const void* pA, const void* pB)
{
    return memcmp(pA, pB, 9);
}

// The median of three 9-byte keys, as a quicksort picks its pivot.
// 0x0000000140B70F30
const unsigned char* sub_0000000140B70F30(const unsigned char* pA, const unsigned char* pB, const unsigned char* pC)
{
    if (Compare_140B70F30(pA, pB) < 0)
    {
        if (Compare_140B70F30(pB, pC) < 0)
            return pB;
        if (Compare_140B70F30(pA, pC) < 0)
            return pC;
        return pA;
    }
    if (Compare_140B70F30(pA, pC) < 0)
        return pA;
    if (Compare_140B70F30(pB, pC) < 0)
        return pC;
    return pB;
}

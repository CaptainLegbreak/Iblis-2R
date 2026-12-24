#include <string.h>

// Compares two 9-byte keys.
inline int Compare_140AF6FC0(const void* pA, const void* pB)
{
    return memcmp(pA, pB, 9);
}

// The median of three 9-byte keys, as a quicksort picks its pivot.
// 0x0000000140AF6FC0
const unsigned char* sub_0000000140AF6FC0(const unsigned char* pA, const unsigned char* pB, const unsigned char* pC)
{
    if (Compare_140AF6FC0(pA, pB) < 0)
    {
        if (Compare_140AF6FC0(pB, pC) < 0)
            return pB;
        if (Compare_140AF6FC0(pA, pC) < 0)
            return pC;
        return pA;
    }
    if (Compare_140AF6FC0(pA, pC) < 0)
        return pA;
    if (Compare_140AF6FC0(pB, pC) < 0)
        return pC;
    return pB;
}

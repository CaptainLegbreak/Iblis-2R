// The count at +0x19B8 of the data-table set, narrowed to 32 bits (Fog's NarrowCast asserts it fits).
#include "D2Assert.h"

struct D2DataTables
{
    char _unk0x0000[0x19B8];
    unsigned long long n19B8;                        // +0x19B8
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x000000014038FE00
unsigned int sub_000000014038FE00(unsigned char nDataFlag)
{
    return NarrowCast<unsigned int>(DATATBLS_GetDataTables(nDataFlag)->n19B8);
}

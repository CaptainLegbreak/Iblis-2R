#include "D2R/Allocator.h"
#include <new>

typedef unsigned long long size_t;

void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280

// Small string with a 16-byte inline buffer; the top bit of nCapacity marks inline storage.
struct ProtoString_1413B9650
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[0x10];                 // 0x18

    ProtoString_1413B9650()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140A691E0();   // 0x0000000140A691E0

// 0x0000000140A69260
void sub_0000000140A69260()
{
    ProtoString_1413B9650* pString = static_cast<ProtoString_1413B9650*>(GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10));
    if (pString)
        new (pString) ProtoString_1413B9650();
    g_0000000141DEAF58 = pString;
    sub_0000000140A6C280(sub_0000000140A691E0);
}

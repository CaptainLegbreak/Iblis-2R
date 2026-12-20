#include "D2R/Allocator.h"
#include <cstring>
#include <new>

typedef unsigned long long size_t;

extern void* g_00000001417A01C8[];   // 0x00000001417A01C8

// The shared value: six pointer-sized fields and a count that starts at zero.
struct Value_140D57B70
{
    void* p00 = nullptr;   // 0x00
    void* p08 = nullptr;   // 0x08
    void* p10 = nullptr;   // 0x10
    void* p18 = nullptr;   // 0x18
    void* p20 = nullptr;   // 0x20
    void* p28 = nullptr;   // 0x28
    int nCount = 0;      // 0x30
};

struct RefCountBase_140D57B70
{
    const void* pVtbl;   // 0x00
    long nUses;          // 0x08
    long nWeaks;         // 0x0C
    RefCountBase_140D57B70() : nUses(1), nWeaks(1) {}
};

// A make_shared control block from the default allocator, holding the value in place.
struct RefCountObj_140D57B70 : RefCountBase_140D57B70
{
    union
    {
        Value_140D57B70 tValue;   // 0x10
    };
    RefCountObj_140D57B70()
    {
        pVtbl = g_00000001417A01C8;
        new (&tValue) Value_140D57B70();
    }
    ~RefCountObj_140D57B70() {}
};

struct SharedPtr_140D57B70
{
    Value_140D57B70* pValue;
    RefCountObj_140D57B70* pRep;
};

// Makes a shared, value-initialised Value_140D57B70.
// 0x0000000140D57B70
SharedPtr_140D57B70 sub_0000000140D57B70()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_140D57B70), 0x10);
    RefCountObj_140D57B70* pRep = pMemory ? new (pMemory) RefCountObj_140D57B70() : 0;
    SharedPtr_140D57B70 tResult;
    tResult.pValue = &pRep->tValue;
    tResult.pRep = pRep;
    return tResult;
}

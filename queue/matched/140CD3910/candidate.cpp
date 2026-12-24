#include "D2R/Allocator.h"
#include <cstring>
#include <new>

typedef unsigned long long size_t;

extern void* g_00000001416B2830[];   // 0x00000001416B2830

// The shared value: six pointer-sized fields and a count that starts at zero.
struct Value_140CD3910
{
    void* p00 = nullptr;   // 0x00
    void* p08 = nullptr;   // 0x08
    void* p10 = nullptr;   // 0x10
    void* p18 = nullptr;   // 0x18
    void* p20 = nullptr;   // 0x20
    void* p28 = nullptr;   // 0x28
    int nCount = 0;      // 0x30
};

struct RefCountBase_140CD3910
{
    const void* pVtbl;   // 0x00
    long nUses;          // 0x08
    long nWeaks;         // 0x0C
    RefCountBase_140CD3910() : nUses(1), nWeaks(1) {}
};

// A make_shared control block from the default allocator, holding the value in place.
struct RefCountObj_140CD3910 : RefCountBase_140CD3910
{
    union
    {
        Value_140CD3910 tValue;   // 0x10
    };
    RefCountObj_140CD3910()
    {
        pVtbl = g_00000001416B2830;
        new (&tValue) Value_140CD3910();
    }
    ~RefCountObj_140CD3910() {}
};

struct SharedPtr_140CD3910
{
    Value_140CD3910* pValue;
    RefCountObj_140CD3910* pRep;
};

// Makes a shared, value-initialised Value_140CD3910.
// 0x0000000140CD3910
SharedPtr_140CD3910 sub_0000000140CD3910()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_140CD3910), 0x10);
    RefCountObj_140CD3910* pRep = pMemory ? new (pMemory) RefCountObj_140CD3910() : 0;
    SharedPtr_140CD3910 tResult;
    tResult.pValue = &pRep->tValue;
    tResult.pRep = pRep;
    return tResult;
}

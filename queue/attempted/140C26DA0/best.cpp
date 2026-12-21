// make_shared for a 0x158-byte session object: one block from the default allocator holds the reference counts
// (both 1) and the value-initialized object, whose name string starts in its inline buffer.
#include "D2R/Allocator.h"

extern void* g_000000014178DAE0[];   // 0x000000014178DAE0
extern void* g_000000014178DBD8[];   // 0x000000014178DBD8

// A string that starts in its own inline buffer (capacity 0x31, top bit: buffer not owned).
struct InlineString_140C26DA0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x90];                         // 0x18

    InlineString_140C26DA0()
        : pData(aBuffer), nSize(0)
    {
        *pData = 0;
        nCapacity = 0x8000000000000031;
    }
};

struct Session_140C26DA0
{
    void** pVtbl = g_000000014178DBD8;          // 0x00
    void* p08 = nullptr;                        // 0x08
    void* p10 = nullptr;                        // 0x10
    int n18 = 0;                                // 0x18
    long long nTimeout = 45000000000;           // 0x20
    long long n28 = 0;                          // 0x28
    void* p30 = nullptr;                        // 0x30
    void* p38 = nullptr;                        // 0x38
    void* p40 = nullptr;                        // 0x40
    bool b48 = false;                           // 0x48
    char pad49[0x07];
    int n50 = 0;                                // 0x50
    char pad54[0x34];
    InlineString_140C26DA0 strName;             // 0x88
    bool b130 = false;                          // 0x130
    char pad131[0x0F];
    bool b140 = false;                          // 0x140
    void* p148 = nullptr;                       // 0x148
    void* p150 = nullptr;                       // 0x150
};

struct RefCountBase_140C26DA0
{
    void** pVtbl;                               // 0x00
    long nUses;                                 // 0x08
    long nWeaks;                                // 0x0C

    RefCountBase_140C26DA0(void** pVtblIn)
        : nUses(1), nWeaks(1)
    {
        pVtbl = pVtblIn;
    }
};

struct RefCountObj_140C26DA0 : RefCountBase_140C26DA0
{
    Session_140C26DA0 tObject;                  // 0x10

    RefCountObj_140C26DA0()
        : RefCountBase_140C26DA0(g_000000014178DAE0), tObject()
    {
    }
};

struct SharedPtr_140C26DA0
{
    Session_140C26DA0* pObject;
    RefCountObj_140C26DA0* pRep;
};

// 0x0000000140C26DA0
SharedPtr_140C26DA0 sub_0000000140C26DA0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_140C26DA0), 16);
    RefCountObj_140C26DA0* pRep = pMemory ? new (pMemory) RefCountObj_140C26DA0() : nullptr;
    SharedPtr_140C26DA0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}

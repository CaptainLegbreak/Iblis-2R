// make_shared for a 0x158-byte session object: one block from the default allocator holds the reference counts
// (both 1) and the value-initialized object, whose name string starts in its inline buffer.
#include "D2R/Allocator.h"

extern void* g_00000001416A0690[];   // 0x00000001416A0690
extern void* g_00000001416A0700[];   // 0x00000001416A0700

// A string that starts in its own inline buffer (capacity 0x31, top bit: buffer not owned).
struct InlineString_140BAC100
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x90];                         // 0x18

    InlineString_140BAC100()
        : pData(aBuffer), nSize(0)
    {
        *pData = 0;
        nCapacity = 0x8000000000000031;
    }
};

struct Session_140BAC100
{
    void** pVtbl = g_00000001416A0700;          // 0x00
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
    InlineString_140BAC100 strName;             // 0x88
    bool b130 = false;                          // 0x130
    char pad131[0x0F];
    bool b140 = false;                          // 0x140
    void* p148 = nullptr;                       // 0x148
    void* p150 = nullptr;                       // 0x150
};

struct RefCountBase_140BAC100
{
    void** pVtbl;                               // 0x00
    long nUses;                                 // 0x08
    long nWeaks;                                // 0x0C

    RefCountBase_140BAC100(void** pVtblIn)
        : nUses(1), nWeaks(1)
    {
        pVtbl = pVtblIn;
    }
};

struct RefCountObj_140BAC100 : RefCountBase_140BAC100
{
    Session_140BAC100 tObject;                  // 0x10

    RefCountObj_140BAC100()
        : RefCountBase_140BAC100(g_00000001416A0690), tObject()
    {
    }
};

struct SharedPtr_140BAC100
{
    Session_140BAC100* pObject;
    RefCountObj_140BAC100* pRep;
};

// 0x0000000140BAC100
SharedPtr_140BAC100 sub_0000000140BAC100()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_140BAC100), 16);
    RefCountObj_140BAC100* pRep = pMemory ? new (pMemory) RefCountObj_140BAC100() : nullptr;
    SharedPtr_140BAC100 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}

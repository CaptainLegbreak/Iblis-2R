#include <new>
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417320F0[];   // 0x00000001417320F0
extern const char g_0000000141806680[];   // 0x0000000141806680

struct String_1413CF4D0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];
};

struct ProtoString_1413B9650;

// The object (constructor out of line at 0x1413CF4D0).
struct Object_1413CF4D0
{
    const void* volatile pVtbl;             // 0x00
    String_1413CF4D0 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    void* pUnk38;                           // 0x38
    void* pUnk40;                           // 0x40
    int nUnk48;                             // 0x48
    ProtoString_1413B9650* pFirst;          // 0x50
    ProtoString_1413B9650* pSecond;         // 0x58

    Object_1413CF4D0();   // 0x00000001413CF4D0
};

// The make_shared block: the counts, then the object (zeroed, constructed, its vptr set again by the most
// derived constructor).
struct Block_1413FE1E0
{
    const void* volatile pVtbl;             // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    union
    {
        Object_1413CF4D0 tObject;           // 0x10
    };

    Block_1413FE1E0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        memset(&tObject, 0, sizeof(tObject));
        new (&tObject) Object_1413CF4D0;
        tObject.pVtbl = g_0000000141806680;
    }
};

struct Shared_1413FE1E0
{
    Object_1413CF4D0* pObject;
    Block_1413FE1E0* pBlock;
};

// make_shared for the object.
// 0x00000001413FE1E0
Shared_1413FE1E0* sub_00000001413FE1E0(Shared_1413FE1E0* pResult)
{
    void* pMemory = GetAllocator()->Allocate(0x70, 0x10);
    Block_1413FE1E0* pBlock = pMemory ? new (pMemory) Block_1413FE1E0 : nullptr;
    pResult->pObject = &pBlock->tObject;
    pResult->pBlock = pBlock;
    return pResult;
}

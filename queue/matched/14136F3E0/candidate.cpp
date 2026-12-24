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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const char g_0000000141719360[];   // 0x0000000141719360

struct String_141340D00
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];
};

struct ProtoString_14132B2C0;

// The object (constructor out of line at 0x141340D00).
struct Object_141340D00
{
    const void* volatile pVtbl;             // 0x00
    String_141340D00 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    void* pUnk38;                           // 0x38
    void* pUnk40;                           // 0x40
    int nUnk48;                             // 0x48
    ProtoString_14132B2C0* pFirst;          // 0x50
    ProtoString_14132B2C0* pSecond;         // 0x58

    Object_141340D00();   // 0x0000000141340D00
};

// The make_shared block: the counts, then the object (zeroed, constructed, its vptr set again by the most
// derived constructor).
struct Block_14136F3E0
{
    const void* volatile pVtbl;             // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    union
    {
        Object_141340D00 tObject;           // 0x10
    };

    Block_14136F3E0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        memset(&tObject, 0, sizeof(tObject));
        new (&tObject) Object_141340D00;
        tObject.pVtbl = g_0000000141719360;
    }
};

struct Shared_14136F3E0
{
    Object_141340D00* pObject;
    Block_14136F3E0* pBlock;
};

// make_shared for the object.
// 0x000000014136F3E0
Shared_14136F3E0* sub_000000014136F3E0(Shared_14136F3E0* pResult)
{
    void* pMemory = GetAllocator()->Allocate(0x70, 0x10);
    Block_14136F3E0* pBlock = pMemory ? new (pMemory) Block_14136F3E0 : nullptr;
    pResult->pObject = &pBlock->tObject;
    pResult->pBlock = pBlock;
    return pResult;
}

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
extern const char g_000000014170B230[];   // 0x000000014170B230

struct String_14136A390
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];
};

// The object (constructor out of line at 0x14136A390).
struct Object_14136A390
{
    const void* volatile pVtbl;             // 0x00
    String_14136A390 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    void* pUnk38;                           // 0x38
    void* pUnk40;                           // 0x40
    int nUnk48;                             // 0x48

    Object_14136A390();   // 0x000000014136A390
};

// The make_shared block: the counts, then the object (zeroed, constructed, its vptr set again by the most
// derived constructor).
struct Block_14136B410
{
    const void* volatile pVtbl;             // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    union
    {
        Object_14136A390 tObject;           // 0x10
    };

    Block_14136B410()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        memset(&tObject, 0, sizeof(tObject));
        new (&tObject) Object_14136A390;
        tObject.pVtbl = g_000000014170B230;
    }
};

struct Shared_14136B410
{
    Object_14136A390* pObject;
    Block_14136B410* pBlock;
};

// make_shared for the object.
// 0x000000014136B410
Shared_14136B410* sub_000000014136B410(Shared_14136B410* pResult)
{
    void* pMemory = GetAllocator()->Allocate(0x60, 0x10);
    Block_14136B410* pBlock = pMemory ? new (pMemory) Block_14136B410 : nullptr;
    pResult->pObject = &pBlock->tObject;
    pResult->pBlock = pBlock;
    return pResult;
}

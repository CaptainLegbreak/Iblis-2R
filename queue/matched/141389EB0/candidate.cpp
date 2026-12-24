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
extern void* g_0000000141714F18[];   // 0x0000000141714F18

// The object (base constructor out of line at 0x141388030).
struct Object_1413881E0
{
    const void* volatile pVtbl;             // 0x00
    char aData[0x70];                       // 0x08
};
struct Message_141388030;
void* sub_0000000141388030(Message_141388030* pThis);   // 0x0000000141388030

// The make_shared block: the counts, then the object (zeroed, constructed, its vptr set again by the most
// derived constructor).
struct Block_141389EB0
{
    const void* volatile pVtbl;             // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    union
    {
        Object_1413881E0 tObject;           // 0x10
    };

    Block_141389EB0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        memset(&tObject, 0, sizeof(tObject));
        sub_0000000141388030(reinterpret_cast<Message_141388030*>(&tObject));
        tObject.pVtbl = g_0000000141714F18;
    }
};

struct Shared_141389EB0
{
    Object_1413881E0* pObject;
    Block_141389EB0* pBlock;
};

// make_shared for the object.
// 0x0000000141389EB0
Shared_141389EB0* sub_0000000141389EB0(Shared_141389EB0* pResult)
{
    void* pMemory = GetAllocator()->Allocate(0x88, 0x10);
    Block_141389EB0* pBlock = pMemory ? new (pMemory) Block_141389EB0 : nullptr;
    pResult->pObject = &pBlock->tObject;
    pResult->pBlock = pBlock;
    return pResult;
}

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
extern void* g_0000000141802038[];   // 0x0000000141802038

// The object (base constructor out of line at 0x141416E50).
struct Object_141417000
{
    const void* volatile pVtbl;             // 0x00
    char aData[0x70];                       // 0x08
};
struct Message_141416E50;
void* sub_0000000141416E50(Message_141416E50* pThis);   // 0x0000000141416E50

// The make_shared block: the counts, then the object (zeroed, constructed, its vptr set again by the most
// derived constructor).
struct Block_141418CD0
{
    const void* volatile pVtbl;             // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    union
    {
        Object_141417000 tObject;           // 0x10
    };

    Block_141418CD0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        memset(&tObject, 0, sizeof(tObject));
        sub_0000000141416E50(reinterpret_cast<Message_141416E50*>(&tObject));
        tObject.pVtbl = g_0000000141802038;
    }
};

struct Shared_141418CD0
{
    Object_141417000* pObject;
    Block_141418CD0* pBlock;
};

// make_shared for the object.
// 0x0000000141418CD0
Shared_141418CD0* sub_0000000141418CD0(Shared_141418CD0* pResult)
{
    void* pMemory = GetAllocator()->Allocate(0x88, 0x10);
    Block_141418CD0* pBlock = pMemory ? new (pMemory) Block_141418CD0 : nullptr;
    pResult->pObject = &pBlock->tObject;
    pResult->pBlock = pBlock;
    return pResult;
}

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
extern const char g_00000001418000F0[];   // 0x00000001418000F0

// A string with its characters inline while short; the top bit of the capacity word is a flag.
struct String_14140F720
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14140F720()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

struct Pair_14140F720
{
    int nFirst;
    int nSecond;

    Pair_14140F720() : nFirst(0), nSecond(0) {}
};

struct Object_14140F720
{
    const void* volatile pVtbl;             // 0x00
    String_14140F720 tName;                 // 0x08
    int n30;                                // 0x30
    Pair_14140F720 t34;                     // 0x34
    Pair_14140F720 t3C;                     // 0x3C

    Object_14140F720() : n30(0)
    {
    }
};

// The make_shared block: the counts, then the object (zeroed, constructed, its vptr set again by the most
// derived constructor).
struct Block_14140F720
{
    const void* volatile pVtbl;             // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    union
    {
        Object_14140F720 tObject;           // 0x10
    };

    Block_14140F720()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        memset(&tObject, 0, sizeof(tObject));
        new (&tObject) Object_14140F720;
        tObject.pVtbl = g_00000001418000F0;
    }
};

struct Shared_14140F720
{
    Object_14140F720* pObject;
    Block_14140F720* pBlock;
};

// make_shared for the object.
// 0x000000014140F720
Shared_14140F720* sub_000000014140F720(Shared_14140F720* pResult)
{
    void* pMemory = GetAllocator()->Allocate(0x58, 0x10);
    Block_14140F720* pBlock = pMemory ? new (pMemory) Block_14140F720 : nullptr;
    pResult->pObject = &pBlock->tObject;
    pResult->pBlock = pBlock;
    return pResult;
}

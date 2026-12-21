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
extern const char g_00000001417FB418[];   // 0x00000001417FB418

struct Object_1413E31D0
{
    const void* volatile pVtbl;             // 0x00
    char* pData;                            // 0x08 (a string with a 16-byte inline buffer)
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18 (top bit: storage not owned)
    union
    {
        char aBuffer[0x10];                 // 0x20
        unsigned long long aWords[2];
    };
    void* p30;                              // 0x30
};

// The make_shared block: the counts, then the object.
struct Block_1413E31D0
{
    const void* volatile pVtbl;             // 0x00; volatile stands in for the compiler-written vptr store
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    Object_1413E31D0 tObject;               // 0x10

    Block_1413E31D0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.aWords[0] = 0;
        tObject.aWords[1] = 0;
        tObject.pData = tObject.aBuffer;
        tObject.nSize = 0;
        tObject.nCapacity = 0x800000000000000Full;
        *(volatile char*)tObject.pData = 0;
        tObject.p30 = 0;
        tObject.pVtbl = g_00000001417FB418;
    }
};

struct Shared_1413E31D0
{
    Object_1413E31D0* pObject;
    Block_1413E31D0* pBlock;
};

// make_shared for the object: one allocation for the counts and the object, whose string starts empty.
// 0x00000001413E31D0
Shared_1413E31D0* sub_00000001413E31D0(Shared_1413E31D0* pResult)
{
    void* pMemory = GetAllocator()->Allocate(0x48, 0x10);
    Block_1413E31D0* pBlock = pMemory ? new (pMemory) Block_1413E31D0 : nullptr;
    Object_1413E31D0* pObject = &pBlock->tObject;
    pResult->pObject = pObject;
    pResult->pBlock = pBlock;
    return pResult;
}

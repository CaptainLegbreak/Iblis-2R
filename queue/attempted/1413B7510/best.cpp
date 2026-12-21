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
extern const char g_0000000141805248[];   // 0x0000000141808408

#pragma pack(push, 4)
struct Object_1413B7510
{
    const void* pVtbl;                      // 0x00
    char* pData;                            // 0x08 (a string with a 16-byte inline buffer)
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18 (top bit: storage not owned)
    char aBuffer[0x10];                     // 0x20
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    int n40;                                // 0x40
};
#pragma pack(pop)

// The make_shared block: the counts, then the object.
struct Block_1413B7510
{
    const void* volatile pVtbl;             // 0x00; volatile stands in for the compiler-written vptr store
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    Object_1413B7510 tObject;                      // 0x10

    Block_1413B7510()
    {
    nUses = 1;
    nWeaks = 1;
    pVtbl = g_00000001417320F0;
    tObject.pVtbl = g_0000000141805248;
    tObject.pData = tObject.aBuffer;
    tObject.nSize = 0;
    tObject.nCapacity = 0x800000000000000Full;
    tObject.pData[0] = 0;
    tObject.p30 = 0;
    tObject.p38 = 0;
    tObject.n40 = 0;
        }
};

struct Shared_1413B7510
{
    Object_1413B7510* pObject;
    Block_1413B7510* pBlock;
};


// make_shared for the object: one allocation for the counts and the object, whose string starts empty.
// 0x00000001413B7510
Shared_1413B7510* sub_00000001413B7510(Shared_1413B7510* pResult)
{
    void* pMemory = GetAllocator()->Allocate(0x58, 0x10);
    Block_1413B7510* pBlock = pMemory ? new (pMemory) Block_1413B7510 : nullptr;
    Object_1413B7510* pObject = &pBlock->tObject;
    pResult->pBlock = pBlock;
    pResult->pObject = pObject;
    return pResult;
}

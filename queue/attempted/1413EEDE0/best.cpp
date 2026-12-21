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
extern const char g_0000000141808408[];   // 0x0000000141808408

#pragma pack(push, 4)
struct Object_1413EEDE0
{
    const void* pVtbl;                      // 0x00
    char* pData;                            // 0x08 (a string with a 16-byte inline buffer)
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18 (top bit: storage not owned)
    char aBuffer[0x10];                     // 0x20
    int n30;                                // 0x30
    unsigned long long n34;                 // 0x34
};
#pragma pack(pop)

// The make_shared block: the counts, then the object.
struct Block_1413EEDE0
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
    Object_1413EEDE0 tObject;                      // 0x10
};

struct Shared_1413EEDE0
{
    Object_1413EEDE0* pObject;
    Block_1413EEDE0* pBlock;
};

// make_shared for the object: one allocation for the counts and the object, whose string starts empty.
// 0x00000001413EEDE0
Shared_1413EEDE0* sub_00000001413EEDE0(Shared_1413EEDE0* pResult)
{
    Block_1413EEDE0* pBlock = (Block_1413EEDE0*)GetAllocator()->Allocate(0x50, 0x10);
    if (pBlock)
    {
        pBlock->nUses = 1;
        pBlock->nWeaks = 1;
        pBlock->pVtbl = g_00000001417320F0;
        pBlock->tObject.pVtbl = g_0000000141808408;
        pBlock->tObject.pData = pBlock->tObject.aBuffer;
        pBlock->tObject.nSize = 0;
        pBlock->tObject.nCapacity = 0x800000000000000Full;
        pBlock->tObject.aBuffer[0] = 0;
        pBlock->tObject.n34 = 0;
        pBlock->tObject.n30 = 0;
    }
    else
        pBlock = 0;
    pResult->pBlock = pBlock;
    pResult->pObject = &pBlock->tObject;
    return pResult;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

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
extern const char g_00000001417FF078[];   // 0x00000001417FF078

struct Inline16_141405640
{
    void* a[2];
};

struct Object_141405640
{
    const void* pVtbl;                      // 0x00
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18  top bit: pData is aInline
    Inline16_141405640 tInline;                // 0x20
    void* p30;                              // 0x30
    void* p38;                              // 0x38
};

struct Block_141405640
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
    Object_141405640 tObject;                     // 0x10
};

struct Shared_141405640
{
    Object_141405640* pObject;                    // 0x00
    Block_141405640* pBlock;                      // 0x08
};

inline Block_141405640* Construct_141405640(Block_141405640* p)
{
    p->nUses = 1;
    p->nWeaks = 1;
    p->pVtbl = g_00000001417320F0;
    p->tObject.tInline = Inline16_141405640();
    p->tObject.pData = (char*)&p->tObject.tInline;
    p->tObject.nSize = 0;
    p->tObject.nCapacity = 0x800000000000000Full;
    p->tObject.pData[0] = 0;
    p->tObject.p30 = nullptr;
    p->tObject.pVtbl = g_00000001417FF078;
    p->tObject.p38 = nullptr;
    return p;
}

// Makes a new shared object (empty string member) in one block with its reference counts.
// 0x0000000141405640
Shared_141405640* sub_0000000141405640(Shared_141405640* pResult)
{
    void* pMemory = GetAllocator()->Alloc(sizeof(Block_141405640), 0x10);
    Block_141405640* pBlock = pMemory ? Construct_141405640((Block_141405640*)pMemory) : nullptr;
    pResult->pBlock = pBlock;
    pResult->pObject = &pBlock->tObject;
    return pResult;
}

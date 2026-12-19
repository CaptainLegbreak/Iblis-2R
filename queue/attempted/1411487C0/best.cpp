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

extern const char g_00000001417C5C08[];   // 0x00000001417C5C08

struct String_1411487C0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
};

struct Block_1411487C0
{
    const void* pVtbl;      // 0x00
    int nUses;              // 0x08
    int nWeaks;             // 0x0C
    String_1411487C0 tValue;    // 0x10
};

struct SharedString_1411487C0
{
    String_1411487C0* pValue;   // 0x00
    Block_1411487C0* pBlock;    // 0x08
};

// 0x00000001411487C0
SharedString_1411487C0* sub_00000001411487C0(SharedString_1411487C0* pResult)
{
    Block_1411487C0* p = (Block_1411487C0*)GetAllocator()->Allocate(0x38, 0x10);
    if (p)
    {
        p->nUses = 1;
        p->nWeaks = 1;
        p->pVtbl = g_00000001417C5C08;
        p->tValue.nCapacity = 0x800000000000000full;
        p->tValue.nSize = 0;
        p->tValue.pData = p->tValue.aBuffer;
        p->tValue.aBuffer[0] = 0;
    }
    pResult->pBlock = p;
    pResult->pValue = &p->tValue;
    return pResult;
}

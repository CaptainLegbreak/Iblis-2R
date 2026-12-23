struct IAllocator_140B6F3D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Storage_140B6F3D0
{
    IAllocator_140B6F3D0* pAllocator;   // 0x00
    char pad8[0x10 - 0x8];
    int nKind;              // 0x10
    char pad14[0x18 - 0x14];
    char tPool[0x40 - 0x18];    // 0x18
    void* pFirst;           // 0x40
    void* pMemory;          // 0x48
    int nCount;             // 0x50
    void* pFree;            // 0x58
    int nFree;              // 0x60
    void* pUsed;            // 0x68
    int nUsed;              // 0x70
};

struct Mapping_140BD0460;
unsigned long sub_0000000140BD0460(Mapping_140BD0460* pThis);   // 0x0000000140BD0460

// 0x0000000140B6F3D0
void sub_0000000140B6F3D0(Storage_140B6F3D0* pStorage)
{
    if (pStorage->nKind == 2)
        pStorage->pAllocator->Free(pStorage->pMemory);
    else
        sub_0000000140BD0460((Mapping_140BD0460*)pStorage->tPool);
    pStorage->pFirst = nullptr;
    pStorage->pMemory = nullptr;
    pStorage->nCount = 0;
    pStorage->pFree = nullptr;
    pStorage->nFree = 0;
    pStorage->pUsed = nullptr;
    pStorage->nUsed = 0;
}

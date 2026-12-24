struct GlobalAllocator_14089CE90
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Array_14089CE90
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x000000014089CE90
void* sub_000000014089CE90(Array_14089CE90* pArray, unsigned long long nMinCapacity)
{
    unsigned long long nCapacity = pArray->nCapacity + pArray->nCapacity / 2;
    if (nCapacity < nMinCapacity)
        nCapacity = nMinCapacity;
    pArray->nCapacity = nCapacity;
    if (!(nCapacity * 64))
        return nullptr;
    return reinterpret_cast<GlobalAllocator_14089CE90*>(&g_0000000141C1DCD0)->Alloc(nCapacity * 64, 8);
}

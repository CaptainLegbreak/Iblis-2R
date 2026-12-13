struct IAllocator_1408D6EE0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Array_1408D6EE0
{
    void* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x00000001408D6EE0
// Grows the capacity by half, or to nMinimum if that is more, and allocates room for that many 0x68-byte elements.
void* sub_00000001408D6EE0(Array_1408D6EE0* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = pArray->nCapacity / 2 + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    unsigned long long nBytes = nCapacity * 0x68;
    if (!nBytes)
        return 0;
    return reinterpret_cast<IAllocator_1408D6EE0*>(&g_0000000141D0CEA0)->Alloc(nBytes, 8);
}

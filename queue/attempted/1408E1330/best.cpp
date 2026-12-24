// Grows a 32-byte-element array to hold nRequired (at least the capacity plus nExtra): allocates the new block,
// moves the elements over with 0x1408E1100, marks the block owned and takes it. False when the allocation fails.
struct Allocator_00000001408D2C50
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
};

extern Allocator_00000001408D2C50* g_0000000141E36910;   // 0x0000000141E36910
// iblis: differs slot 1 is the allocator's Alloc(size, alignment) and its block is returned here; the other units only use other slots

struct Array_1408E1330
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_00000001408E1100(Array_1408E1330* pArray, void* pNewData);   // 0x00000001408E1100

// 0x00000001408E1330
bool sub_00000001408E1330(Array_1408E1330* pArray, unsigned long long nRequired, unsigned long long nExtra)
{
    unsigned long long nCapacity = pArray->nCapacity;
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nExtra;
        if (nNew < nRequired)
            nNew = nRequired;
        unsigned long long nSize = nNew * 32;
        if (!nSize)
            return false;
        void* pNewData = g_0000000141E36910->Alloc(nSize, 8);
        if (!pNewData)
            return false;
        pArray->nCapacity = nNew;
        sub_00000001408E1100(pArray, pNewData);
        pArray->bNotOwned = 0;
        pArray->pData = pNewData;
    }
    return true;
}

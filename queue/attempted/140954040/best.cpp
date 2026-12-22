// Grows a 32-byte-element array to hold nRequired (at least the capacity plus nExtra): allocates the new block,
// moves the elements over with 0x140953A70, marks the block owned and takes it. False when the allocation fails.
struct Allocator_0000000140944580
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
};

extern Allocator_0000000140944580* g_0000000141F25B80;   // 0x0000000141F25B80
// iblis: differs slot 1 is the allocator's Alloc(size, alignment) and its block is returned here; the other units only use other slots

struct Array_140954040
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_0000000140953A70(Array_140954040* pArray, void* pNewData);   // 0x0000000140953A70

// 0x0000000140954040
bool sub_0000000140954040(Array_140954040* pArray, unsigned long long nRequired, unsigned long long nExtra)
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
        void* pNewData = g_0000000141F25B80->Alloc(nSize, 8);
        if (!pNewData)
            return false;
        pArray->nCapacity = nNew;
        sub_0000000140953A70(pArray, pNewData);
        pArray->bNotOwned = 0;
        pArray->pData = pNewData;
    }
    return true;
}

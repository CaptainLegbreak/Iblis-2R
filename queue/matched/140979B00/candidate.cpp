// Grows an array's capacity by half (at least to nRequired), keeps the flag bit, and allocates the new block of
// 0x38-byte elements from the global allocator (nullptr when the size is zero).

struct Allocator_0000000140979B00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
};

extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Array_0000000140979B00
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};

// 0x0000000140979B00
void* sub_0000000140979B00(Array_0000000140979B00* pThis, unsigned long long nRequired)
{
    unsigned long long nCapacity = pThis->nCapacity + (pThis->nCapacity >> 1);
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    unsigned long long nSize = nCapacity * 0x38;
    if (!nSize)
        return nullptr;
    return reinterpret_cast<Allocator_0000000140979B00*>(&g_0000000141D0CEA0)->Alloc(nSize, 8);
}

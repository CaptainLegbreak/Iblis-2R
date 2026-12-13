struct Allocator_0000000140944580
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
};

extern Allocator_0000000140944580* g_0000000141F25B80;   // 0x0000000141F25B80
// iblis: differs slot 1 is the allocator's Alloc(size, alignment) and its block is returned here; the other units only use other slots

struct Array_0000000140944580
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};

// 0x0000000140944580
void* sub_0000000140944580(Array_0000000140944580* pThis, unsigned long long nRequired)
{
    unsigned long long nCapacity = pThis->nCapacity + (pThis->nCapacity >> 1);
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    unsigned long long nSize = nCapacity * 16;
    if (!nSize)
        return nullptr;
    return g_0000000141F25B80->Alloc(nSize, 8);
}

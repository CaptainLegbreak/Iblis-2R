struct D2Interface14092C060Strc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
};

extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910

struct Array_00000001408D2C50
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};

// 0x00000001408D2C50
void* sub_00000001408D2C50(Array_00000001408D2C50* pThis, unsigned long long nRequired)
{
    unsigned long long nCapacity = pThis->nCapacity + (pThis->nCapacity >> 1);
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    unsigned long long nSize = nCapacity * 16;
    if (!nSize)
        return nullptr;
    return g_0000000141E36910->Alloc(nSize, 8);
}

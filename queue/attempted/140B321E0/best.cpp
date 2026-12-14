extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned long long nSize);

struct IAllocator_140B321E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Item_140B321E0
{
    char aData[0x2C];
};

struct Array_140B321E0
{
    IAllocator_140B321E0* pAllocator;   // 0x00
    Item_140B321E0* pData;              // 0x08
    unsigned int nCount;                // 0x10
    unsigned int nCapacity;             // 0x14
};

template <class T> static inline const T& Max_140B321E0(const T& a, const T& b) { return a < b ? b : a; }
static inline void SetCapacity_140B321E0(Array_140B321E0* pThis, unsigned int nCapacity)
{
    Item_140B321E0* pData = (Item_140B321E0*)pThis->pAllocator->Alloc(sizeof(Item_140B321E0) * (unsigned long long)nCapacity, 4);
    unsigned long long nCount = pThis->nCount;
    if (nCount)
        memcpy(pData, pThis->pData, nCount * sizeof(Item_140B321E0));
    pThis->pAllocator->Free(pThis->pData);
    pThis->pData = pData;
    pThis->nCapacity = nCapacity;
}

// Grows the array's storage to hold at least nRequired items: half again the old capacity, never below 8, then
// moves the items over and frees the old block.
// 0x0000000140B321E0
void sub_0000000140B321E0(Array_140B321E0* pThis, unsigned int nRequired)
{
    unsigned int nCapacity = pThis->nCapacity;
    if (nRequired > nCapacity)
    {
        unsigned int nGrow = nCapacity + nCapacity / 2;
        unsigned int nMin = 8;
        SetCapacity_140B321E0(pThis, Max_140B321E0(Max_140B321E0(nGrow, nRequired), nMin));
    }
}

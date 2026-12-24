struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140843D40
{
    char unk0x00[0x08];
    void* pData;                            // 0x08
    long long nSize;                        // 0x10
    long long nCapacity;                    // 0x18  negative: the buffer is not owned
};

void sub_0000000140843D40(Element_140843D40* pBegin, Element_140843D40* pEnd);   // 0x0000000140843D40

struct Array_00000001409070C0
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};
void* sub_00000001409070C0(Array_00000001409070C0* pThis, unsigned long long nRequired);   // 0x00000001409070C0
void sub_00000001409072C0(Element_140843D40* pFirst, Element_140843D40* pLast, void* pDest);   // 0x00000001409072C0

struct Allocator_0000000140906D30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

// Reserves room for nRequired elements: moves the elements into a larger block, destroys the old ones, frees the old
// block unless it is borrowed, and marks the new one as owned.
// 0x0000000140906D30
void sub_0000000140906D30(Array_00000001409070C0* pThis, unsigned long long nRequired)
{
    if (nRequired > pThis->nCapacity)
    {
        void* pNew = sub_00000001409070C0(pThis, nRequired);
        Element_140843D40* pFirst = static_cast<Element_140843D40*>(pThis->pData);
        sub_00000001409072C0(pFirst, pFirst + pThis->nCount, pNew);
        pFirst = static_cast<Element_140843D40*>(pThis->pData);
        sub_0000000140843D40(pFirst, pFirst + pThis->nCount);
        if (!pThis->bFlag && pThis->pData)
            reinterpret_cast<Allocator_0000000140906D30*>(&g_0000000141C1DCD0)->Free(pThis->pData);
        pThis->pData = pNew;
        pThis->bFlag = 0;
    }
}

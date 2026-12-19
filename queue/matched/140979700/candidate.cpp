struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140979C10
{
    char unk0x00[0x08];
    void* pData;                            // 0x08
    long long nSize;                        // 0x10
    long long nCapacity;                    // 0x18  negative: the buffer is not owned
};

void sub_0000000140979C10(Element_140979C10* pBegin, Element_140979C10* pEnd);   // 0x0000000140979C10

struct Array_0000000140979A90
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};
void* sub_0000000140979A90(Array_0000000140979A90* pThis, unsigned long long nRequired);   // 0x0000000140979A90
void sub_0000000140979D00(Element_140979C10* pFirst, Element_140979C10* pLast, void* pDest);   // 0x0000000140979D00

struct Allocator_0000000140979700
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

// Reserves room for nRequired elements: moves the elements into a larger block, destroys the old ones, frees the old
// block unless it is borrowed, and marks the new one as owned.
// 0x0000000140979700
void sub_0000000140979700(Array_0000000140979A90* pThis, unsigned long long nRequired)
{
    if (nRequired > pThis->nCapacity)
    {
        void* pNew = sub_0000000140979A90(pThis, nRequired);
        Element_140979C10* pFirst = static_cast<Element_140979C10*>(pThis->pData);
        sub_0000000140979D00(pFirst, pFirst + pThis->nCount, pNew);
        pFirst = static_cast<Element_140979C10*>(pThis->pData);
        sub_0000000140979C10(pFirst, pFirst + pThis->nCount);
        if (!pThis->bFlag && pThis->pData)
            reinterpret_cast<Allocator_0000000140979700*>(&g_0000000141D0CEA0)->Free(pThis->pData);
        pThis->pData = pNew;
        pThis->bFlag = 0;
    }
}

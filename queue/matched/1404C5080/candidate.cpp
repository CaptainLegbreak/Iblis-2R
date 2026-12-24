struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1401742E0;
void sub_00000001401742E0(Element_1401742E0* pFirst, Element_1401742E0* pLast);   // 0x00000001401742E0

struct Element_1404C5080
{
    char aData[0x28];
};

struct Owner_1404C5080
{
    char unk0x00[0x08];
    Element_1404C5080* pData;           // 0x08
    unsigned long long nCount;          // 0x10
    long long nCapacity;                // 0x18: negative, storage not owned
    char unk0x20[0xC0 - 0x20];
    bool bConstructed;                  // 0xC0
};

// Destroys the held array of 0x28-byte elements if it was constructed, frees owned storage, and marks it empty.
// 0x00000001404C5080
void sub_00000001404C5080(Owner_1404C5080* pOwner)
{
    if (pOwner->bConstructed)
    {
        sub_00000001401742E0((Element_1401742E0*)pOwner->pData, (Element_1401742E0*)(pOwner->pData + pOwner->nCount));
        if (pOwner->nCapacity >= 0)
        {
            void* pMemory = pOwner->pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pOwner->pData = nullptr;
        }
    }
    pOwner->bConstructed = false;
}

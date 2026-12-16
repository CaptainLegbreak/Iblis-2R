struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Slot_140C0AB40
{
    unsigned char aData[0xDA8];
    bool bConstructed;                      // 0xDA8
    unsigned char aPadDA9[7];
};

void sub_0000000140C0B2C0(Slot_140C0AB40* pSlot);   // 0x0000000140C0B2C0

struct Array_140C0AB40
{
    Slot_140C0AB40* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

// Destroys every constructed slot, then frees the storage when the array owns it.
// 0x0000000140C0AB40
void sub_0000000140C0AB40(Array_140C0AB40* pArray)
{
    Slot_140C0AB40* pEnd = pArray->pData + pArray->nCount;
    for (Slot_140C0AB40* pSlot = pArray->pData; pSlot != pEnd; ++pSlot)
    {
        if (pSlot->bConstructed)
        {
            sub_0000000140C0B2C0(pSlot);
        }
        pSlot->bConstructed = false;
    }

    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

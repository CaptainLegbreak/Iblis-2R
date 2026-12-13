struct IAllocator_140615AC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

void sub_0000000140BC7C80(void* pPool);   // 0x0000000140BC7C80
void sub_0000000140069240(void* pList);   // 0x0000000140069240

struct Object_140615AC0
{
    char pad_0[8];
    char list_8[0x30 - 8];
    IAllocator_140615AC0* pAllocator;   // first member of the pool at +0x30
    char pad_38[0xA8 - 0x38];
    void* pBuffer;
    int nPad_B0;
    int nCount_B4;
    char pad_B8[0xC4 - 0xB8];
    int nCount_C4;
};

// Resets the object: clears its counters, empties the pool, frees its buffer and clears the list.
// 0x0000000140615AC0
void sub_0000000140615AC0(Object_140615AC0* pThis)
{
    pThis->nCount_C4 = 0;
    sub_0000000140BC7C80(&pThis->pAllocator);
    if (pThis->pBuffer)
    {
        pThis->pAllocator->Free(pThis->pBuffer);
        pThis->pBuffer = nullptr;
    }
    pThis->nCount_B4 = 0;
    sub_0000000140069240(pThis->list_8);
}

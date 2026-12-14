// Destroys an owned array of 0x78-byte elements: frees each element's owned buffer at +8, then the array storage.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1404D4D50
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

struct Element_1404D4D50
{
    char unk0x00[0x8];
    void* pData;                            // 0x08
    unsigned long long nCount;              // 0x10
    long long nCapacity;                    // 0x18  negative: storage not owned
    char unk0x20[0x78 - 0x20];

    ~Element_1404D4D50()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Array_1404D4D50
{
    Element_1404D4D50* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x00000001404D4D50
void sub_00000001404D4D50(Array_1404D4D50* pArray)
{
    Element_1404D4D50* pBegin = pArray->pData;
    Element_1404D4D50* pEnd = pBegin + pArray->nCount;
    for (Element_1404D4D50* pElement = pBegin; pElement != pEnd; ++pElement)
        pElement->~Element_1404D4D50();
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

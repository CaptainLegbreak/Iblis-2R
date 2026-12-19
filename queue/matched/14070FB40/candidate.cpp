struct SharedPtr_140548190;
// 0x000000014070FB40: destroys a range of 0x118-byte records, each starting with an array of 0x10-byte elements
// that owns its storage unless the capacity is negative.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14057F740
{
    char _unk0x00[0x10];
};

struct Record_14070FB40
{
    Element_14057F740* pData;       // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
    char aRest[0x118 - 0x18];
};

void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

// 0x000000014070FB40
void sub_000000014070FB40(Record_14070FB40* pFirst, Record_14070FB40* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        sub_0000000140548190(reinterpret_cast<SharedPtr_140548190*>(pFirst->pData), reinterpret_cast<SharedPtr_140548190*>(pFirst->pData + pFirst->nCount));
        if (pFirst->nCapacity >= 0)
        {
            void* pMemory = pFirst->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pFirst->pData = nullptr;
        }
    }
}

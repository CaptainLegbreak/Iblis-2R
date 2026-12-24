// 0x0000000140528A90: destroys a range of 0x68-byte records, each starting with an array of 0x10-byte elements
// that owns its storage unless the capacity is negative.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140510D30
{
    char _unk0x00[0x10];
};

struct Record_140528A90
{
    Element_140510D30* pData;       // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
    char aRest[0x68 - 0x18];
};

struct SharedPtr_1404D9940;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

// 0x0000000140528A90
void sub_0000000140528A90(Record_140528A90* pFirst, Record_140528A90* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        sub_00000001404D9940((SharedPtr_1404D9940*)pFirst->pData, (SharedPtr_1404D9940*)(pFirst->pData + pFirst->nCount));
        if (pFirst->nCapacity >= 0)
        {
            void* pMemory = pFirst->pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pFirst->pData = nullptr;
        }
    }
}

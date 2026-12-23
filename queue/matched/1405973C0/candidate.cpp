// 0x00000001405973C0: destroys a range of 0x68-byte records, each starting with an array of 0x10-byte elements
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

struct Record_1405973C0
{
    Element_14057F740* pData;       // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
    char aRest[0x68 - 0x18];
};

struct SharedPtr_140548190;
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

// 0x00000001405973C0
void sub_00000001405973C0(Record_1405973C0* pFirst, Record_1405973C0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        sub_0000000140548190((SharedPtr_140548190*)pFirst->pData, (SharedPtr_140548190*)(pFirst->pData + pFirst->nCount));
        if (pFirst->nCapacity >= 0)
        {
            void* pMemory = pFirst->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pFirst->pData = nullptr;
        }
    }
}

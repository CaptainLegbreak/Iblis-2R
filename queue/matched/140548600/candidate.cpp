// Destroys a range of 0x290-byte entries: each one's inline vector of 0x138-byte items is destroyed through
// 0x1405487D0, then its heap storage (when the capacity's sign bit does not mark it inline) is freed and cleared through the
// default allocator.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140533E80
{
    char unk0x00[0x138];
};
struct Entry_140548600
{
    Element_140533E80* pData;
    unsigned long long nSize;   // 0x08
    long long nCapacity;   // 0x10
    char unk0x18[0x278];
};
void sub_00000001405487D0(Element_140533E80* pFirst, Element_140533E80* pLast);   // 0x00000001405487D0

// 0x0000000140548600
void sub_0000000140548600(Entry_140548600* pFirst, Entry_140548600* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        sub_00000001405487D0(pFirst->pData, pFirst->pData + pFirst->nSize);
        if (pFirst->nCapacity >= 0)
        {
            void* pMemory = pFirst->pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pFirst->pData = nullptr;
        }
    }
}

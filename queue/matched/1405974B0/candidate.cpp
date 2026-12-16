// Destroys the 0x6A0-byte elements in [pFirst, pLast): each releases its owned object, destroys its entry array
// and frees the array's memory when it owns it.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014091E930(void* pObject);   // 0x000000014091E930
// iblis: differs releases the object passed in rcx; the tree declares it with no parameters

struct Entry_405975B0;
void sub_00000001405975B0(Entry_405975B0* pFirst, Entry_405975B0* pLast);   // 0x00000001405975B0

struct Entry_405975B0
{
    char aData[0xD0];
};

struct EntryArray_1405974B0
{
    Entry_405975B0* pData;          // 0x00
    unsigned long long nCount;      // 0x08
    long long nHandle;              // 0x10

    ~EntryArray_1405974B0()
    {
        sub_00000001405975B0(pData, pData + nCount);
        if (nHandle >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Element_1405974B0
{
    EntryArray_1405974B0 tEntries;  // 0x000
    char pad018[0x698 - 0x018];
    void* pObject;                  // 0x698

    ~Element_1405974B0()
    {
        if (pObject)
            sub_000000014091E930(pObject);
    }
};

// 0x00000001405974B0
void sub_00000001405974B0(Element_1405974B0* pFirst, Element_1405974B0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_1405974B0();
}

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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void Release(void* pObject);   // 0x00000001408AD340
// iblis: differs releases the object passed in rcx; the tree declares it with no parameters

struct Entry_405975B0;
void sub_0000000140528C80(Entry_405975B0* pFirst, Entry_405975B0* pLast);   // 0x0000000140528C80

struct Entry_405975B0
{
    char aData[0xD0];
};

struct EntryArray_140528B80
{
    Entry_405975B0* pData;          // 0x00
    unsigned long long nCount;      // 0x08
    long long nHandle;              // 0x10

    ~EntryArray_140528B80()
    {
        sub_0000000140528C80(pData, pData + nCount);
        if (nHandle >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Element_140528B80
{
    EntryArray_140528B80 tEntries;  // 0x000
    char pad018[0x698 - 0x018];
    void* pObject;                  // 0x698

    ~Element_140528B80()
    {
        if (pObject)
            Release(pObject);
    }
};

// 0x0000000140528B80
void sub_0000000140528B80(Element_140528B80* pFirst, Element_140528B80* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140528B80();
}

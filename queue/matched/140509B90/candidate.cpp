// Removes the element at an index by moving the last element into its place and dropping the last one.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_405975B0
{
    long long aData[0xD0 / 8];
};
void sub_0000000140528C80(Entry_405975B0* pFirst, Entry_405975B0* pLast);   // 0x0000000140528C80

struct Resource_1408AD340
{
    void Release();   // 0x00000001408AD340
};

struct Array_140510BD0;
void sub_0000000140510BD0(Array_140510BD0* pThis, Array_140510BD0* pOther);   // 0x0000000140510BD0
struct Record_14050F4E0;
Record_14050F4E0* sub_000000014050F4E0(Record_14050F4E0* pThis, Record_14050F4E0* pOther);   // 0x000000014050F4E0

struct List_140509B90
{
    Entry_405975B0* pData;                  // 0x000
    unsigned long long nSize;               // 0x008
    long long nCapacity;                    // 0x010, negative: storage not owned
    Entry_405975B0 aInline[8];              // 0x018
};

struct Entry_140509B90
{
    List_140509B90 tList;                   // 0x000
    Resource_1408AD340* pResource;          // 0x698

    Entry_140509B90(Entry_140509B90&& t)
    {
        tList.pData = tList.aInline;
        tList.nSize = 0;
        tList.nCapacity = (long long)0x8000000000000008ull;
        sub_0000000140510BD0((Array_140510BD0*)&tList, (Array_140510BD0*)&t.tList);
        pResource = t.pResource;
        t.pResource = nullptr;
    }
};

struct Owner_140509B90
{
    char unk0x00[0x38];
    Entry_140509B90* pBegin;                // 0x38
    Entry_140509B90* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x0000000140509B90
void Owner_140509B90::RemoveAt(unsigned long long nIndex)
{
    Entry_140509B90 tLast(static_cast<Entry_140509B90&&>(pEnd[-1]));
    sub_000000014050F4E0((Record_14050F4E0*)&pBegin[nIndex], (Record_14050F4E0*)&tLast);
    Entry_140509B90* pBack = pEnd - 1;
    if (pBack->pResource)
        pBack->pResource->Release();
    sub_0000000140528C80(pBack->tList.pData, pBack->tList.pData + pBack->tList.nSize);
    if (pBack->tList.nCapacity >= 0)
    {
        void* pMemory = pBack->tList.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pBack->tList.pData = nullptr;
    }
    --pEnd;
    if (tLast.pResource)
        tLast.pResource->Release();
    sub_0000000140528C80(tLast.tList.pData, tLast.tList.pData + tLast.tList.nSize);
    if (tLast.tList.nCapacity >= 0)
    {
        void* pMemory = tLast.tList.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

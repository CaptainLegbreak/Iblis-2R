// Removes the element at an index by moving the last element into its place and dropping the last one.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_405975B0
{
    long long aData[0xD0 / 8];
};
void sub_00000001405975B0(Entry_405975B0* pFirst, Entry_405975B0* pLast);   // 0x00000001405975B0

struct Resource_14091E930
{
    void Release();   // 0x000000014091E930
};

struct Array_14057F5E0;
void sub_000000014057F5E0(Array_14057F5E0* pThis, Array_14057F5E0* pOther);   // 0x000000014057F5E0
struct Record_14057DEF0;
Record_14057DEF0* sub_000000014057DEF0(Record_14057DEF0* pThis, Record_14057DEF0* pOther);   // 0x000000014057DEF0

struct List_1405785A0
{
    Entry_405975B0* pData;                  // 0x000
    unsigned long long nSize;               // 0x008
    long long nCapacity;                    // 0x010, negative: storage not owned
    Entry_405975B0 aInline[8];              // 0x018
};

struct Entry_1405785A0
{
    List_1405785A0 tList;                   // 0x000
    Resource_14091E930* pResource;          // 0x698

    Entry_1405785A0(Entry_1405785A0&& t)
    {
        tList.pData = tList.aInline;
        tList.nSize = 0;
        tList.nCapacity = (long long)0x8000000000000008ull;
        sub_000000014057F5E0((Array_14057F5E0*)&tList, (Array_14057F5E0*)&t.tList);
        pResource = t.pResource;
        t.pResource = nullptr;
    }
};

struct Owner_1405785A0
{
    char unk0x00[0x38];
    Entry_1405785A0* pBegin;                // 0x38
    Entry_1405785A0* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x00000001405785A0
void Owner_1405785A0::RemoveAt(unsigned long long nIndex)
{
    Entry_1405785A0 tLast(static_cast<Entry_1405785A0&&>(pEnd[-1]));
    sub_000000014057DEF0((Record_14057DEF0*)&pBegin[nIndex], (Record_14057DEF0*)&tLast);
    Entry_1405785A0* pBack = pEnd - 1;
    if (pBack->pResource)
        pBack->pResource->Release();
    sub_00000001405975B0(pBack->tList.pData, pBack->tList.pData + pBack->tList.nSize);
    if (pBack->tList.nCapacity >= 0)
    {
        void* pMemory = pBack->tList.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pBack->tList.pData = nullptr;
    }
    --pEnd;
    if (tLast.pResource)
        tLast.pResource->Release();
    sub_00000001405975B0(tLast.tList.pData, tLast.tList.pData + tLast.tList.nSize);
    if (tLast.tList.nCapacity >= 0)
    {
        void* pMemory = tLast.tList.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

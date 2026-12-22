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

struct SharedPtr_140548190
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08
};
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

struct Member38_14057E040;
void sub_000000014057ED20(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057ED20
Member38_14057E040* sub_000000014057F740(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057F740

struct List_14070EC80
{
    SharedPtr_140548190* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
    SharedPtr_140548190 aInline[16];         // 0x18
};

struct Entry_14070EC80
{
    List_14070EC80 tList;                   // 0x00

    Entry_14070EC80(Entry_14070EC80&& t)
    {
        tList.nSize = 0;
        tList.pData = tList.aInline;
        tList.nCapacity = (long long)0x8000000000000010ull;
        sub_000000014057ED20((Member38_14057E040*)&tList, (Member38_14057E040*)&t.tList);
    }
};

struct Owner_14070EC80
{
    char unk0x00[0x38];
    Entry_14070EC80* pBegin;                // 0x38
    Entry_14070EC80* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x000000014070EC80
void Owner_14070EC80::RemoveAt(unsigned long long nIndex)
{
    Entry_14070EC80 tLast(static_cast<Entry_14070EC80&&>(pEnd[-1]));
    sub_000000014057F740((Member38_14057E040*)&pBegin[nIndex], (Member38_14057E040*)&tLast);
    List_14070EC80& tBack = pEnd[-1].tList;
    sub_0000000140548190(tBack.pData, tBack.pData + tBack.nSize);
    if (tBack.nCapacity >= 0)
    {
        void* pMemory = tBack.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        tBack.pData = nullptr;
    }
    --pEnd;
    sub_0000000140548190(tLast.tList.pData, tLast.tList.pData + tLast.tList.nSize);
    if (tLast.tList.nCapacity >= 0)
    {
        void* pMemory = tLast.tList.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

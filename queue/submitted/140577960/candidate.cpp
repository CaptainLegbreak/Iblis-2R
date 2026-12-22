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
struct Outer_14057DA40;
Outer_14057DA40* sub_000000014057DA40(Outer_14057DA40* pThis, Outer_14057DA40* pRight);   // 0x000000014057DA40

struct List_140577960
{
    SharedPtr_140548190* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
    SharedPtr_140548190 aInline[4];         // 0x18
};

struct Entry_140577960
{
    List_140577960 tList;                   // 0x00
    int n58;                                // 0x58
    long long n60;                          // 0x60

    Entry_140577960(Entry_140577960&& t)
    {
        tList.pData = tList.aInline;
        tList.nSize = 0;
        tList.nCapacity = (long long)0x8000000000000004ull;
        sub_000000014057ED20((Member38_14057E040*)&tList, (Member38_14057E040*)&t.tList);
        n58 = t.n58;
        n60 = t.n60;
    }
};

struct Owner_140577960
{
    char unk0x00[0x38];
    Entry_140577960* pBegin;                // 0x38
    Entry_140577960* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x0000000140577960
void Owner_140577960::RemoveAt(unsigned long long nIndex)
{
    Entry_140577960 tLast(static_cast<Entry_140577960&&>(pEnd[-1]));
    sub_000000014057DA40((Outer_14057DA40*)&pBegin[nIndex], (Outer_14057DA40*)&tLast);
    List_140577960& tBack = pEnd[-1].tList;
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

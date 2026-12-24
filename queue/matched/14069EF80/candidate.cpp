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

struct SharedPtr_1404D9940
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08
};
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

struct Member38_14050F630;
void sub_0000000140510310(Member38_14050F630* pThis, Member38_14050F630* pRight);   // 0x0000000140510310
Member38_14050F630* sub_0000000140510D30(Member38_14050F630* pThis, Member38_14050F630* pRight);   // 0x0000000140510D30

struct List_14069EF80
{
    SharedPtr_1404D9940* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
    SharedPtr_1404D9940 aInline[16];         // 0x18
};

struct Entry_14069EF80
{
    List_14069EF80 tList;                   // 0x00

    Entry_14069EF80(Entry_14069EF80&& t)
    {
        tList.nSize = 0;
        tList.pData = tList.aInline;
        tList.nCapacity = (long long)0x8000000000000010ull;
        sub_0000000140510310((Member38_14050F630*)&tList, (Member38_14050F630*)&t.tList);
    }
};

struct Owner_14069EF80
{
    char unk0x00[0x38];
    Entry_14069EF80* pBegin;                // 0x38
    Entry_14069EF80* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x000000014069EF80
void Owner_14069EF80::RemoveAt(unsigned long long nIndex)
{
    Entry_14069EF80 tLast(static_cast<Entry_14069EF80&&>(pEnd[-1]));
    sub_0000000140510D30((Member38_14050F630*)&pBegin[nIndex], (Member38_14050F630*)&tLast);
    List_14069EF80& tBack = pEnd[-1].tList;
    sub_00000001404D9940(tBack.pData, tBack.pData + tBack.nSize);
    if (tBack.nCapacity >= 0)
    {
        void* pMemory = tBack.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        tBack.pData = nullptr;
    }
    --pEnd;
    sub_00000001404D9940(tLast.tList.pData, tLast.tList.pData + tLast.tList.nSize);
    if (tLast.tList.nCapacity >= 0)
    {
        void* pMemory = tLast.tList.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

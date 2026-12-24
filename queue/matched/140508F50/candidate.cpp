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
struct Outer_14050F030;
Outer_14050F030* sub_000000014050F030(Outer_14050F030* pThis, Outer_14050F030* pRight);   // 0x000000014050F030

struct List_140508F50
{
    SharedPtr_1404D9940* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
    SharedPtr_1404D9940 aInline[4];         // 0x18
};

struct Entry_140508F50
{
    List_140508F50 tList;                   // 0x00
    int n58;                                // 0x58
    long long n60;                          // 0x60

    Entry_140508F50(Entry_140508F50&& t)
    {
        tList.pData = tList.aInline;
        tList.nSize = 0;
        tList.nCapacity = (long long)0x8000000000000004ull;
        sub_0000000140510310((Member38_14050F630*)&tList, (Member38_14050F630*)&t.tList);
        n58 = t.n58;
        n60 = t.n60;
    }
};

struct Owner_140508F50
{
    char unk0x00[0x38];
    Entry_140508F50* pBegin;                // 0x38
    Entry_140508F50* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x0000000140508F50
void Owner_140508F50::RemoveAt(unsigned long long nIndex)
{
    Entry_140508F50 tLast(static_cast<Entry_140508F50&&>(pEnd[-1]));
    sub_000000014050F030((Outer_14050F030*)&pBegin[nIndex], (Outer_14050F030*)&tLast);
    List_140508F50& tBack = pEnd[-1].tList;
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

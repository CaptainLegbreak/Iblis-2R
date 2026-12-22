struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014091E930(void* pOwned);   // 0x000000014091E930
// iblis: differs releases the object passed in rcx; the tree declares it with no parameters

struct Entry_405975B0;
void sub_00000001405975B0(Entry_405975B0* pFirst, Entry_405975B0* pLast);   // 0x00000001405975B0

struct Element_1405786F0 { char aData[0xD0]; };

// An eight-slot small array of 0xD0-byte entries and an owned object.
struct Object_1405786F0
{
    Element_1405786F0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative when the storage is not owned
    Element_1405786F0 aStorage[8];          // 0x18
    void* pOwned;                           // 0x698
};
void sub_000000014057F5E0(Object_1405786F0* pThis, Object_1405786F0* pOther);   // 0x000000014057F5E0
Object_1405786F0* sub_000000014057DEF0(Object_1405786F0* pThis, Object_1405786F0* pOther);   // 0x000000014057DEF0

struct Owner_1405786F0
{
    char aUnk00[0x38];
    Object_1405786F0* pFirst;               // 0x38
};

// Swaps two entries of the vector of 0x6A0-byte objects through a temporary.
// 0x00000001405786F0
void sub_00000001405786F0(Owner_1405786F0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Object_1405786F0* pA = &pThis->pFirst[nFirst];
    Object_1405786F0* pB = &pThis->pFirst[nSecond];
    Object_1405786F0 tTemp;
    tTemp.pData = tTemp.aStorage;
    tTemp.nCount = 0;
    tTemp.nCapacity = (long long)0x8000000000000008ull;
    sub_000000014057F5E0(&tTemp, pA);
    tTemp.pOwned = pA->pOwned;
    pA->pOwned = nullptr;
    sub_000000014057DEF0(pA, pB);
    if (pB != &tTemp)
    {
        sub_00000001405975B0((Entry_405975B0*)pB->pData, (Entry_405975B0*)(pB->pData + pB->nCount));
        if (pB->nCapacity >= 0)
        {
            void* pMemory = pB->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pB->pData = 0;
        }
        sub_000000014057F5E0(pB, &tTemp);
    }
    if (pB->pOwned)
        sub_000000014091E930(pB->pOwned);
    void* pOwned = tTemp.pOwned;
    Element_1405786F0* pEnd = tTemp.pData + tTemp.nCount;
    Element_1405786F0* pBegin = tTemp.pData;
    pB->pOwned = pOwned;
    tTemp.pOwned = nullptr;
    sub_00000001405975B0((Entry_405975B0*)pBegin, (Entry_405975B0*)pEnd);
    if (tTemp.nCapacity >= 0)
    {
        void* pMemory = tTemp.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

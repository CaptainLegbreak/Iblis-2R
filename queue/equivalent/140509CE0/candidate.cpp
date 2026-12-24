struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_00000001408AD340(void* pOwned);   // 0x00000001408AD340
// iblis: differs releases the object passed in rcx; the tree declares it with no parameters

struct Entry_405975B0;
void sub_0000000140528C80(Entry_405975B0* pFirst, Entry_405975B0* pLast);   // 0x0000000140528C80

struct Element_140509CE0 { char aData[0xD0]; };

// An eight-slot small array of 0xD0-byte entries and an owned object.
struct Object_140509CE0
{
    Element_140509CE0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative when the storage is not owned
    Element_140509CE0 aStorage[8];          // 0x18
    void* pOwned;                           // 0x698
};
void sub_0000000140510BD0(Object_140509CE0* pThis, Object_140509CE0* pOther);   // 0x0000000140510BD0
Object_140509CE0* sub_000000014050F4E0(Object_140509CE0* pThis, Object_140509CE0* pOther);   // 0x000000014050F4E0

struct Owner_140509CE0
{
    char aUnk00[0x38];
    Object_140509CE0* pFirst;               // 0x38
};

// Swaps two entries of the vector of 0x6A0-byte objects through a temporary.
// 0x0000000140509CE0
void sub_0000000140509CE0(Owner_140509CE0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Object_140509CE0* pA = &pThis->pFirst[nFirst];
    Object_140509CE0* pB = &pThis->pFirst[nSecond];
    Object_140509CE0 tTemp;
    tTemp.pData = tTemp.aStorage;
    tTemp.nCount = 0;
    tTemp.nCapacity = (long long)0x8000000000000008ull;
    sub_0000000140510BD0(&tTemp, pA);
    tTemp.pOwned = pA->pOwned;
    pA->pOwned = nullptr;
    sub_000000014050F4E0(pA, pB);
    if (pB != &tTemp)
    {
        sub_0000000140528C80((Entry_405975B0*)pB->pData, (Entry_405975B0*)(pB->pData + pB->nCount));
        if (pB->nCapacity >= 0)
        {
            void* pMemory = pB->pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pB->pData = 0;
        }
        sub_0000000140510BD0(pB, &tTemp);
    }
    if (pB->pOwned)
        sub_00000001408AD340(pB->pOwned);
    void* pOwned = tTemp.pOwned;
    Element_140509CE0* pEnd = tTemp.pData + tTemp.nCount;
    Element_140509CE0* pBegin = tTemp.pData;
    pB->pOwned = pOwned;
    tTemp.pOwned = nullptr;
    sub_0000000140528C80((Entry_405975B0*)pBegin, (Entry_405975B0*)pEnd);
    if (tTemp.nCapacity >= 0)
    {
        void* pMemory = tTemp.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

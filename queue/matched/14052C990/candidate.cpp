struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1401A97E0;
void Assign(Array_1401A97E0* pThis, Array_1401A97E0* pOther);   // 0x00000001401A97E0
struct Object_14052FCF0;
Object_14052FCF0* sub_000000014052FCF0(Object_14052FCF0* pThis, Object_14052FCF0* pOther);   // 0x000000014052FCF0

struct Block_14052FCF0
{
    unsigned char aData[0x50];
};

struct SmallVector_14052FCF0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative while the inline slot is used
    unsigned long long aInline[1];          // 0x18

    SmallVector_14052FCF0(SmallVector_14052FCF0&& tOther)
    {
        pData = aInline;
        nSize = 0;
        nCapacity = (long long)0x8000000000000001;
        Assign((Array_1401A97E0*)this, (Array_1401A97E0*)&tOther);
    }
    ~SmallVector_14052FCF0()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Object_14052FCF0
{
    Block_14052FCF0 tBlock;                 // 0x00
    SmallVector_14052FCF0 tVector;          // 0x50
    unsigned long long nValue70;            // 0x70
    unsigned char nValue78;                 // 0x78
    unsigned char nValue79;                 // 0x79

    Object_14052FCF0(Object_14052FCF0&& tOther)
        : tBlock(tOther.tBlock), tVector((SmallVector_14052FCF0&&)tOther.tVector), nValue70(tOther.nValue70),
          nValue78(tOther.nValue78), nValue79(tOther.nValue79)
    {
    }
    Object_14052FCF0& operator=(Object_14052FCF0&& tOther) { return *sub_000000014052FCF0(this, &tOther); }
};

template <typename T> inline void Swap(T& tFirst, T& tSecond)
{
    T tTemp((T&&)tFirst);
    tFirst = (T&&)tSecond;
    tSecond = (T&&)tTemp;
}

struct List_14052C990
{
    char aUnknown00[0x38];
    Object_14052FCF0* pBegin;               // 0x38
};

// Swaps two of the list's records.
// 0x000000014052C990
void sub_000000014052C990(List_14052C990* pList, unsigned long long nFirst, unsigned long long nSecond)
{
    Swap(pList->pBegin[nFirst], pList->pBegin[nSecond]);
}

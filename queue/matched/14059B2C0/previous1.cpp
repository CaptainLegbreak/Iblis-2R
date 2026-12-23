struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct SmallVector_14059E590;
void Assign(SmallVector_14059E590* pThis, SmallVector_14059E590* pOther);   // 0x00000001401EBDB0
struct Object_14059E620;
Object_14059E620* sub_000000014059E620(Object_14059E620* pThis, Object_14059E620* pOther);   // 0x000000014059E620

struct Block_14059E620
{
    unsigned char aData[0x50];
};

struct SmallVector_14059E620
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative while the inline slot is used
    unsigned long long aInline[1];          // 0x18

    SmallVector_14059E620(SmallVector_14059E620&& tOther)
    {
        pData = aInline;
        nSize = 0;
        nCapacity = (long long)0x8000000000000001;
        Assign((SmallVector_14059E590*)this, (SmallVector_14059E590*)&tOther);
    }
    ~SmallVector_14059E620()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Object_14059E620
{
    Block_14059E620 tBlock;                 // 0x00
    SmallVector_14059E620 tVector;          // 0x50
    unsigned long long nValue70;            // 0x70
    unsigned char nValue78;                 // 0x78
    unsigned char nValue79;                 // 0x79

    Object_14059E620(Object_14059E620&& tOther)
        : tBlock(tOther.tBlock), tVector((SmallVector_14059E620&&)tOther.tVector), nValue70(tOther.nValue70),
          nValue78(tOther.nValue78), nValue79(tOther.nValue79)
    {
    }
    Object_14059E620& operator=(Object_14059E620&& tOther) { return *sub_000000014059E620(this, &tOther); }
};

template <typename T> inline void Swap(T& tFirst, T& tSecond)
{
    T tTemp((T&&)tFirst);
    tFirst = (T&&)tSecond;
    tSecond = (T&&)tTemp;
}

struct List_14059B2C0
{
    char aUnknown00[0x38];
    Object_14059E620* pBegin;               // 0x38
};

// Swaps two of the list's records.
// 0x000000014059B2C0
void sub_000000014059B2C0(List_14059B2C0* pList, unsigned long long nFirst, unsigned long long nSecond)
{
    Swap(pList->pBegin[nFirst], pList->pBegin[nSecond]);
}

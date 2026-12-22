struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014084CCB0(void* pObject);   // 0x000000014084CCB0
void sub_000000014091C340(void* pItem);   // 0x000000014091C340
// iblis: differs takes the item, which the other units' callers leave out

struct Item_14059EB00
{
    char unk0x000[0x110];
    void* pData;                    // 0x110
    unsigned long long nSize;       // 0x118
    long long nCapacity;            // 0x120
    char aBuffer[0x1C8 - 0x128];    // 0x128
    void* pObject;                  // 0x1C8
    char unk0x1D0[0x10];
    void* pItem;                    // 0x1E0

    Item_14059EB00(Item_14059EB00&& other) noexcept;   // 0x00000001405A1DF0
    ~Item_14059EB00()
    {
        if (pItem)
            sub_000000014091C340(pItem);
        if (pObject)
            sub_000000014084CCB0(pObject);
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

void sub_00000001405A20E0(Item_14059EB00* pDst, Item_14059EB00* pSrc);   // 0x00000001405A20E0

struct Pool_14059EB00
{
    char aPad[0x38];
    Item_14059EB00* pElements;     // 0x38
};

// 0x000000014059EB00
void sub_000000014059EB00(Pool_14059EB00* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Item_14059EB00* pA = &pPool->pElements[nIndexA];
    Item_14059EB00* pB = &pPool->pElements[nIndexB];
    Item_14059EB00 tTmp(static_cast<Item_14059EB00&&>(*pA));
    sub_00000001405A20E0(pA, pB);
    sub_00000001405A20E0(pB, &tTmp);
}

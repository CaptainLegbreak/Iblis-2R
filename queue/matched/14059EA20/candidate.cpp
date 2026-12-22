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

struct Owner_1405A2080;
void sub_00000001405A2080(Owner_1405A2080* pItem);   // 0x00000001405A2080

struct Pool_14059EA20
{
    char aPad[0x38];
    Item_14059EB00* pBegin;         // 0x38
    Item_14059EB00* pEnd;           // 0x40
};

// Removes a component of an EnTT storage by moving the last one into its place and dropping the last.
// 0x000000014059EA20
void sub_000000014059EA20(Pool_14059EA20* pPool, unsigned long long nIndex)
{
    Item_14059EB00 tLast(static_cast<Item_14059EB00&&>(pPool->pEnd[-1]));
    sub_00000001405A20E0(&pPool->pBegin[nIndex], &tLast);
    sub_00000001405A2080(reinterpret_cast<Owner_1405A2080*>(pPool->pEnd - 1));
    --pPool->pEnd;
}

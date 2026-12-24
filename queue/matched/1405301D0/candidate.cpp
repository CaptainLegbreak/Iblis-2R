struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_00000001407DBB70(void* pObject);   // 0x00000001407DBB70
void Release(void* pItem);   // 0x00000001408AAD30
// iblis: differs takes the item, which the other units' callers leave out

struct Item_1405301D0
{
    char unk0x000[0x110];
    void* pData;                    // 0x110
    unsigned long long nSize;       // 0x118
    long long nCapacity;            // 0x120
    char aBuffer[0x1C8 - 0x128];    // 0x128
    void* pObject;                  // 0x1C8
    char unk0x1D0[0x10];
    void* pItem;                    // 0x1E0

    Item_1405301D0(Item_1405301D0&& other) noexcept;   // 0x00000001405334C0
    ~Item_1405301D0()
    {
        if (pItem)
            Release(pItem);
        if (pObject)
            sub_00000001407DBB70(pObject);
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

void sub_00000001405337B0(Item_1405301D0* pDst, Item_1405301D0* pSrc);   // 0x00000001405337B0

struct Pool_1405301D0
{
    char aPad[0x38];
    Item_1405301D0* pElements;     // 0x38
};

// 0x00000001405301D0
void sub_00000001405301D0(Pool_1405301D0* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Item_1405301D0* pA = &pPool->pElements[nIndexA];
    Item_1405301D0* pB = &pPool->pElements[nIndexB];
    Item_1405301D0 tTmp(static_cast<Item_1405301D0&&>(*pA));
    sub_00000001405337B0(pA, pB);
    sub_00000001405337B0(pB, &tTmp);
}

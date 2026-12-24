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

struct Owner_140533750;
void sub_0000000140533750(Owner_140533750* pItem);   // 0x0000000140533750

struct Pool_1405300F0
{
    char aPad[0x38];
    Item_1405301D0* pBegin;         // 0x38
    Item_1405301D0* pEnd;           // 0x40
};

// Removes a component of an EnTT storage by moving the last one into its place and dropping the last.
// 0x00000001405300F0
void sub_00000001405300F0(Pool_1405300F0* pPool, unsigned long long nIndex)
{
    Item_1405301D0 tLast(static_cast<Item_1405301D0&&>(pPool->pEnd[-1]));
    sub_00000001405337B0(&pPool->pBegin[nIndex], &tLast);
    sub_0000000140533750(reinterpret_cast<Owner_140533750*>(pPool->pEnd - 1));
    --pPool->pEnd;
}

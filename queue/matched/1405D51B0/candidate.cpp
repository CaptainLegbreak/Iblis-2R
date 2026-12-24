struct Entry_1405D52B0
{
    int nKey;                               // 0x00
    char unk0x04[4];
    void** ppItems;                         // 0x08
    char unk0x10[0x40 - 0x10];
};

struct Table_1405D52B0;
Entry_1405D52B0* sub_00000001405D52B0(const Table_1405D52B0* pTable, const int* pKey);   // 0x00000001405D52B0

struct Inner_1405D51B0
{
    char unk0x000[0x1A8];
    unsigned char nKey;                     // 0x1A8
    char unk0x1A9[0x1D0 - 0x1A9];
    char map1D0[0x10];                      // 0x1D0, searched by 0x1405D52B0
};

struct Holder_1405D51B0
{
    char unk0x00[0x20];
    Inner_1405D51B0* pInner;                // 0x20
};

struct Object_1405D51B0
{
    char unk0x000[0x2A8];
    Holder_1405D51B0* pHolder;              // 0x2A8
    char unk0x2B0[0x2C0 - 0x2B0];
    int nIndexA;                            // 0x2C0
    int nIndexB;                            // 0x2C4
};

inline void* GetItem_1405D51B0(Inner_1405D51B0* pInner, int nIndex)
{
    if (nIndex != -1)
    {
        int nKey = pInner->nKey;
        return sub_00000001405D52B0((const Table_1405D52B0*)pInner->map1D0, &nKey)->ppItems[nIndex];
    }
    return nullptr;
}

// Looks up the entry for the inner object's key and returns its item at nIndexB (null when anything is missing or the index is -1).
// 0x00000001405D51B0
void* sub_00000001405D51B0(Object_1405D51B0* pThis)
{
    Holder_1405D51B0* pHolder = pThis->pHolder;
    if (!pHolder || !pHolder->pInner)
        return nullptr;
    return GetItem_1405D51B0(pHolder->pInner, pThis->nIndexB);
}

struct Entry_140644C20
{
    int nKey;                               // 0x00
    char unk0x04[4];
    void** ppItems;                         // 0x08
    char unk0x10[0x40 - 0x10];
};

struct Table_140644C20;
Entry_140644C20* sub_0000000140644C20(const Table_140644C20* pTable, const int* pKey);   // 0x0000000140644C20

struct Inner_140644B20
{
    char unk0x000[0x1A8];
    unsigned char nKey;                     // 0x1A8
    char unk0x1A9[0x1D0 - 0x1A9];
    char map1D0[0x10];                      // 0x1D0, searched by 0x140644C20
};

struct Holder_140644B20
{
    char unk0x00[0x20];
    Inner_140644B20* pInner;                // 0x20
};

struct Object_140644B20
{
    char unk0x000[0x2A8];
    Holder_140644B20* pHolder;              // 0x2A8
    char unk0x2B0[0x2C0 - 0x2B0];
    int nIndexA;                            // 0x2C0
    int nIndexB;                            // 0x2C4
};

inline void* GetItem_140644B20(Inner_140644B20* pInner, int nIndex)
{
    if (nIndex != -1)
    {
        int nKey = pInner->nKey;
        return sub_0000000140644C20((const Table_140644C20*)pInner->map1D0, &nKey)->ppItems[nIndex];
    }
    return nullptr;
}

// Looks up the entry for the inner object's key and returns its item at nIndexB (null when anything is missing or the index is -1).
// 0x0000000140644B20
void* sub_0000000140644B20(Object_140644B20* pThis)
{
    Holder_140644B20* pHolder = pThis->pHolder;
    if (!pHolder || !pHolder->pInner)
        return nullptr;
    return GetItem_140644B20(pHolder->pInner, pThis->nIndexB);
}

struct Item_14122AE30;
int sub_000000014122B250(const Item_14122AE30* pItem);   // 0x000000014122B250

struct UnknownFields_14122AE30
{
    void* p00;
    void* pCount;                   // 0x08, non-null when fields are present
};

struct UnknownFieldSet_14122AE30
{
    UnknownFields_14122AE30* pFields;

    bool empty() const { return pFields == 0 || pFields->pCount == 0; }
};
int sub_0000000140A6CFB0(const UnknownFieldSet_14122AE30* pUnknown);   // 0x0000000140A6CFB0

struct Message_14122AE30
{
    void* pVtbl;
    UnknownFieldSet_14122AE30 tUnknown;     // 0x08
    char pad10[0x14 - 0x10];
    int nCachedSize;                        // 0x14
    Item_14122AE30** pItems;                // 0x18
    int nItems;                             // 0x20
};

// Protobuf ByteSize: one tag byte plus the size of each repeated item, plus any unknown fields; caches the result.
// 0x000000014122AE30
int sub_000000014122AE30(Message_14122AE30* pThis)
{
    int nTotal = 0;
    nTotal += 1 * pThis->nItems;
    for (int i = 0; i < pThis->nItems; i++)
        nTotal += sub_000000014122B250(pThis->pItems[i]);
    if (!pThis->tUnknown.empty())
        nTotal += sub_0000000140A6CFB0(&pThis->tUnknown);
    pThis->nCachedSize = nTotal;
    return nTotal;
}

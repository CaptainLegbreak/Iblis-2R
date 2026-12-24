// Looks the item up with a key built from this record's handle and two ids, of kind 34.
struct Key_0000000140F3E7D0
{
    void* pHandle;
    int nFirst;
    int nSecond;
    int nKind;
};

// The key sits behind 16 bytes this caller never fills: the original frame keeps that room below the key.
struct KeySlot_0000000140F3E7D0
{
    void* aReserved[2];
    Key_0000000140F3E7D0 tKey;
};

struct Record_0000000140F3E7D0
{
    void* pHandle;
    int nFirst;
    int nSecond;
};

struct Key_0000000140F3E6B0;
void* sub_0000000140F3B600(void* pContext, void* pOut, int nA, int nB, Key_0000000140F3E6B0* pKey, void* pName);   // 0x0000000140F3B600

// 0x0000000140F3E7D0
void* sub_0000000140F3E7D0(const Record_0000000140F3E7D0* pThis, void* pContext, void* pName, int nA, int nB)
{
    KeySlot_0000000140F3E7D0 tSlot;
    tSlot.tKey.pHandle = pThis->pHandle;
    tSlot.tKey.nFirst = pThis->nFirst;
    tSlot.tKey.nSecond = pThis->nSecond;
    tSlot.tKey.nKind = 0x22;
    return sub_0000000140F3B600(pContext, 0, nA, nB, reinterpret_cast<Key_0000000140F3E6B0*>(&tSlot.tKey), pName);
}

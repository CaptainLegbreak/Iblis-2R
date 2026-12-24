struct D2ActiveRoomStrc;

struct ItemData_1402E24B0
{
    unsigned char aUnk00[0x18];
    unsigned int dwFlags;            // 0x18
};

struct D2ClientStrc
{
    unsigned char aUnk00[0x18];
    unsigned long long ullAccountId; // 0x18
};

struct D2PlayerDataStrc
{
    unsigned char aUnk00[0xF0];
    D2ClientStrc* pClient;           // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                  // 0x00
    int dwClassId;                   // 0x04
    unsigned int dwUnitId;           // 0x08
    int dwMode;                      // 0x0C
    union
    {
        ItemData_1402E24B0* pItemData;   // 0x10
        D2PlayerDataStrc* pPlayerData;   // 0x10
    };
};

struct D2GameStrc
{
    unsigned char aUnk00[0x106];
    unsigned char nItemsTxtVersion;  // 0x106
};

// Which item to make, and where.
struct ItemPlace_1402E24B0
{
    int nClassId;
    unsigned short nX;
    unsigned short nY;
    unsigned char nMode;
    int nUnk0C;
    int nUnk10;
    int nSocketed;
    void* pUnk18;
};

int sub_00000001402328B0(unsigned char nTableVersion, const void* pData, unsigned long long nSize, int bSave,
                         ItemPlace_1402E24B0* pPlace, int nVersion);   // 0x00000001402328B0
D2UnitStrc* sub_00000001402E24B0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, const void* pData, int nSize, int nError,
                                 const ItemPlace_1402E24B0* pPlace, int* pBytesUsed, int nVersion);   // 0x00000001402E24B0
void sub_0000000140238380(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
int sub_00000001402D3520(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwItemId, unsigned int dwTargetId, int bUnk);   // 0x00000001402D3520
void* sub_000000014022C850(D2UnitStrc* pItem, unsigned char* pResult);   // 0x000000014022C850
void sub_00000001402E4020(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001402E4020
void sub_000000014032A3A0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0
void sub_000000014075F490(const char* szLogName, const char* szFormat, ...);   // 0x000000014075F490

inline ItemData_1402E24B0* GetItemData(D2UnitStrc* pItem)
{
    return pItem && pItem->dwUnitType == 4 ? pItem->pItemData : nullptr;
}
inline int CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    ItemData_1402E24B0* pData = GetItemData(pItem);
    if (!pData)
        return 0;
    return (pData->dwFlags & dwFlag) != 0;
}
inline D2ClientStrc* GetClient(D2UnitStrc* pPlayer)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
        return nullptr;
    return pPlayer->pPlayerData->pClient;
}
inline unsigned short GetNameId(D2UnitStrc* pUnit) { return pUnit ? (unsigned short)pUnit->dwClassId : 0xFFFF; }

// Reads one item, and those in its sockets, from a saved game's item list.
// 0x000000014035B220
int sub_000000014035B220(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc** ppItem, const unsigned char** ppData,
                         const unsigned char* pEnd, int nVersion, int nBytes)
{
    const unsigned char* pData = *ppData;
    *ppItem = nullptr;
    ItemPlace_1402E24B0 tPlace;
    const int nSize = (int)(pEnd - pData);
    nBytes = nSize;
    sub_00000001402328B0(pGame->nItemsTxtVersion, pData, nSize, 1, &tPlace, nVersion);
    if (tPlace.nClassId == -1)
        return 0;
    D2UnitStrc* pItem = sub_00000001402E24B0(pGame, nullptr, pData, nSize, 0, &tPlace, &nBytes, nVersion);
    if (!pItem)
        return 0;
    int i = 0;
    pData += nBytes;
    if (tPlace.nSocketed > 0)
    {
    const int nSocketed = tPlace.nSocketed;
    for (; i < nSocketed; ++i)
    {
        const int nSize = (int)(pEnd - pData);
        nBytes = nSize;
        sub_00000001402328B0(pGame->nItemsTxtVersion, pData, nSize, 1, &tPlace, nVersion);
        D2UnitStrc* pSocketed = sub_00000001402E24B0(pGame, nullptr, pData, nSize, 0, &tPlace, &nBytes, nVersion);
        if (!pSocketed)
            goto fail;
        pData += nBytes;
        sub_0000000140238380(pSocketed, 4);
        if (!sub_00000001402D3520(pGame, pPlayer, pSocketed->dwUnitId, pItem->dwUnitId, 1))
            goto fail;
    }
    }
    if (CheckItemFlag(pItem, 0x4000000) && !sub_000000014022C850(pItem, nullptr))
    {
        sub_00000001402E4020(pGame, pItem);
        pItem = nullptr;
        sub_000000014075F490("ITEM", "FA454263-EC65-43EE-B05E-23127062668E Game Account Id: %llu, NameId: %04X",
                             GetClient(pPlayer)->ullAccountId, GetNameId(pItem));
    }
    *ppData = pData;
    *ppItem = pItem;
    return 1;
fail:
    sub_000000014032A3A0(pGame, pItem);
    return 0;
}

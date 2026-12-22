struct D2ActiveRoomStrc;

struct ItemData_14032B810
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
        ItemData_14032B810* pItemData;   // 0x10
        D2PlayerDataStrc* pPlayerData;   // 0x10
    };
};

struct D2GameStrc
{
    unsigned char aUnk00[0x106];
    unsigned char nItemsTxtVersion;  // 0x106
};

// Which item to make, and where.
struct ItemPlace_14032B810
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

int sub_0000000140279650(unsigned char nTableVersion, const void* pData, unsigned long long nSize, int bSave,
                         ItemPlace_14032B810* pPlace, int nVersion);   // 0x0000000140279650
D2UnitStrc* sub_000000014032B810(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, const void* pData, int nSize, int nError,
                                 const ItemPlace_14032B810* pPlace, int* pBytesUsed, int nVersion);   // 0x000000014032B810
void sub_000000014027F320(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
int sub_000000014031CF90(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwItemId, unsigned int dwTargetId, int bUnk);   // 0x000000014031CF90
void* sub_00000001402734E0(D2UnitStrc* pItem, unsigned char* pResult);   // 0x00000001402734E0
void sub_000000014032D2F0(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x000000014032D2F0
void sub_00000001403757F0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0
void sub_00000001407D03D0(const char* szLogName, const char* szFormat, ...);   // 0x00000001407D03D0

inline ItemData_14032B810* GetItemData(D2UnitStrc* pItem)
{
    return pItem && pItem->dwUnitType == 4 ? pItem->pItemData : nullptr;
}
inline int CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    ItemData_14032B810* pData = GetItemData(pItem);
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
// 0x00000001403A6F20
int sub_00000001403A6F20(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc** ppItem, const unsigned char** ppData,
                         const unsigned char* pEnd, int nVersion, int nBytes)
{
    const unsigned char* pData = *ppData;
    *ppItem = nullptr;
    ItemPlace_14032B810 tPlace;
    const int nSize = (int)(pEnd - pData);
    nBytes = nSize;
    sub_0000000140279650(pGame->nItemsTxtVersion, pData, nSize, 1, &tPlace, nVersion);
    if (tPlace.nClassId == -1)
        return 0;
    D2UnitStrc* pItem = sub_000000014032B810(pGame, nullptr, pData, nSize, 0, &tPlace, &nBytes, nVersion);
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
        sub_0000000140279650(pGame->nItemsTxtVersion, pData, nSize, 1, &tPlace, nVersion);
        D2UnitStrc* pSocketed = sub_000000014032B810(pGame, nullptr, pData, nSize, 0, &tPlace, &nBytes, nVersion);
        if (!pSocketed)
            goto fail;
        pData += nBytes;
        sub_000000014027F320(pSocketed, 4);
        if (!sub_000000014031CF90(pGame, pPlayer, pSocketed->dwUnitId, pItem->dwUnitId, 1))
            goto fail;
    }
    }
    if (CheckItemFlag(pItem, 0x4000000) && !sub_00000001402734E0(pItem, nullptr))
    {
        sub_000000014032D2F0(pGame, pItem);
        pItem = nullptr;
        sub_00000001407D03D0("ITEM", "FA454263-EC65-43EE-B05E-23127062668E Game Account Id: %llu, NameId: %04X",
                             GetClient(pPlayer)->ullAccountId, GetNameId(pItem));
    }
    *ppData = pData;
    *ppItem = pItem;
    return 1;
fail:
    sub_00000001403757F0(pGame, pItem);
    return 0;
}

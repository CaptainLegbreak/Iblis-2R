// Re-creates an item from its saved record: the record's level, id, spawn kind, position, quality, quantity,
// durability, file index, flags, seeds, ear level and name go into an item-drop request; the new item gets the
// record's file index back and, when it is an item with data, the record's byte at +0x30.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(memcpy, strlen)

struct D2SeedStrc;
struct D2GameStrc;
struct D2ActiveRoomStrc;
struct D2UnitStrc;
struct D2ItemDropStrc
{
    D2UnitStrc* pUnit;                               // +0x00
    D2SeedStrc* pSeed;                               // +0x08
    D2GameStrc* pGame;                               // +0x10
    int nItemLvl;                                    // +0x18
    char _unk0x1C[0x4];
    int nId;                                         // +0x20
    int nSpawnType;                                  // +0x24
    int nX;                                          // +0x28
    int nY;                                          // +0x2C
    D2ActiveRoomStrc* pRoom;                         // +0x30
    unsigned short wUnitInitFlags;                   // +0x38
    unsigned short wItemFormat;                      // +0x3A
    int bForce;                                      // +0x3C
    int nQuality;                                    // +0x40
    int nQuantity;                                   // +0x44
    int nMinDur;                                     // +0x48
    int nMaxDur;                                     // +0x4C
    int nItemIndex;                                  // +0x50
    unsigned int dwFlags1;                           // +0x54
    unsigned int dwSeed;                             // +0x58
    unsigned int dwItemSeed;                         // +0x5C
    unsigned char eEarLvl;                           // +0x60
    char _unk0x61[0x7];
    char szName[61];                                 // +0x68
    char _unk0xA5[0x1B];
    unsigned int dwFlags2;                           // +0xC0
    char _unk0xC4[0x4];
};
D2UnitStrc* sub_000000014032B9C0(D2GameStrc*, D2ItemDropStrc*, int);   // 0x000000014032B9C0

struct ItemData_140310BA0
{
    char pad00[0x55];
    unsigned char b55;                      // 0x55
};
struct Unit
{
    int type;
    unsigned char reserved[12];
    ItemData_140310BA0* data;
};
void sub_0000000140273BC0(Unit* item, int fileIndex);   // 0x0000000140273BC0

#pragma pack(push, 1)
struct SavedItem_140310BA0
{
    char pad00[2];
    int nItemLvl;                           // 0x02
    int nId;                                // 0x06
    unsigned char nSpawnType;               // 0x0A
    unsigned char nQuality;                 // 0x0B
    int nQuantity;                          // 0x0C
    int nMinDur;                            // 0x10
    int nMaxDur;                            // 0x14
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    int nFileIndex;                         // 0x20
    unsigned int dwFlags1;                  // 0x24
    unsigned int dwSeed;                    // 0x28
    unsigned int dwItemSeed;                // 0x2C
    unsigned char b30;                      // 0x30
    unsigned char nEarLvl;                  // 0x31
    char szName[0x3D];                      // 0x32
    unsigned short wItemFormat;             // 0x6F
};
#pragma pack(pop)

// 0x0000000140310BA0
Unit* sub_0000000140310BA0(D2GameStrc* pGame, const SavedItem_140310BA0* pSaved)
{
    D2ItemDropStrc tDrop = {};
    tDrop.pGame = pGame;
    tDrop.wItemFormat = pSaved->wItemFormat;
    tDrop.nItemLvl = pSaved->nItemLvl;
    tDrop.nId = pSaved->nId;
    tDrop.nSpawnType = pSaved->nSpawnType;
    tDrop.nX = pSaved->nX;
    tDrop.nY = pSaved->nY;
    tDrop.nQuality = pSaved->nQuality;
    tDrop.nQuantity = pSaved->nQuantity;
    tDrop.nMinDur = pSaved->nMinDur;
    tDrop.nMaxDur = pSaved->nMaxDur;
    tDrop.dwSeed = pSaved->dwSeed;
    tDrop.dwItemSeed = pSaved->dwItemSeed;
    tDrop.dwFlags1 = pSaved->dwFlags1;
    tDrop.nItemIndex = pSaved->nFileIndex;
    tDrop.pRoom = nullptr;
    tDrop.wUnitInitFlags = 1;
    tDrop.bForce = 1;
    const unsigned long long nFull = strlen(pSaved->szName);
    const unsigned long long nLength = nFull < 0x3C ? nFull : 0x3C;
    memcpy(tDrop.szName, pSaved->szName, nLength);
    tDrop.szName[nLength] = 0;
    tDrop.eEarLvl = pSaved->nEarLvl;
    Unit* pItem = (Unit*)sub_000000014032B9C0(pGame, &tDrop, 0);
    if (pItem)
    {
        sub_0000000140273BC0(pItem, pSaved->nFileIndex);
        if (pItem->type == 4 && pItem->data)
            pItem->data->b55 = pSaved->b30;
    }
    return pItem;
}

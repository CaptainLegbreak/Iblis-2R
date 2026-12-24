// CUNIT_GetUnitName
// After Iblis-Codex's CUNIT_GetUnitName (1.14d 0x00464A60, Source/D2Client/UNIT/CUnit.cpp). D2R looks its strings up
// by key with a fallback and wraps an object's own name in a string view.
#include "D2Assert.h"

struct D2ActiveRoomStrc;

struct D2ObjectsTxt
{
    char unk0x000[0x42];
    char szName[0xFA - 0x42];               // 0x42
    unsigned char nDoorName;                // 0xFA
    char unk0x0FB[0x127 - 0xFB];
    unsigned char nShrineFlags;             // 0x127
    char unk0x128[0x12F - 0x128];
    unsigned char nLockable;                // 0x12F
    char unk0x130[0x163 - 0x130];
    unsigned char nOpenWarp;                // 0x163
};

struct D2ObjectDataStrc
{
    D2ObjectsTxt* pObjectTxt;               // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x0C - 0x08];
    int mode;                               // 0x00C
    D2ObjectDataStrc* pObjectData;          // 0x010
    char unk0x018[0x160 - 0x18];
    D2UnitStrc* pRoomNext;                  // 0x160
    char unk0x168[0x1BD - 0x168];
    unsigned char nVersion;                 // 0x1BD
};

struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x40 - 0x08];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0xA8 - 0x44];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};

struct Record_140214DE0
{
    char unk0x000[0xFC];
    unsigned short wNameStr;                // 0xFC
};

struct Record_1400670E0
{
    char unk0x00[0x36];
    unsigned short wNameStr;                // 0x36
};

struct Record_140239E80
{
    char unk0x00[0x12];
    unsigned short wNameStr;                // 0x12
};

extern "C" unsigned long long strlen(const char* szText);
#pragma intrinsic(strlen)

struct StringView_1401A9400
{
    const char* pData;
    unsigned long long nSize;
    StringView_1401A9400(const char* szText) : pData(szText)
    {
        unsigned long long nLength = 0;
        if (*szText)
            nLength = strlen(szText);
        nSize = nLength;
    }
};

extern void* g_00000001419018F8;   // 0x00000001419018F8

Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
const char* sub_00000001400671E0(D2UnitStrc* pUnit);   // 0x00000001400671E0
void* sub_000000014006C930(D2ActiveRoomStrc* pRoom, D2UnitStrc* pTile);   // 0x000000014006C930
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
unsigned char sub_0000000140236B10(D2UnitStrc* pUnit);   // 0x0000000140236B10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void* sub_0000000140239E80(D2UnitStrc* pUnit);   // 0x0000000140239E80
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

inline void* D2LANG_GetStringByName(const StringView_1401A9400& tName)
{
    return sub_0000000140477D70(&tName);
}

inline void* D2LANG_GetStringFromTblIndex(unsigned short wKey)
{
    return sub_0000000140477C70(wKey, g_00000001419018F8);
}

inline D2UnitStrc* DUNGEON_GetFirstUnitInRoom(D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pRoom);
    return pRoom->pUnitFirst;
}

inline D2UnitStrc* CUNIT_FindTileUnit(D2ActiveRoomStrc* pRoom)
{
    for (D2UnitStrc* pUnit = DUNGEON_GetFirstUnitInRoom(pRoom); pUnit; pUnit = pUnit->pRoomNext)
    {
        if (pUnit->dwUnitType == 5)
            return pUnit;
    }
    return nullptr;
}

inline int UNITS_IsShrine(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 2 && (pUnit->pObjectData->pObjectTxt->nShrineFlags & 1);
}

// 0x000000014006C9C0
void* CUNIT_GetUnitName(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);

    unsigned char o_nVersion = pUnit->nVersion;
    unsigned char& nVersion = o_nVersion;   // non-original: the alias keeps the original's load order
    switch (pUnit->dwUnitType)
    {
    case 2:
    {
        if (pUnit->pObjectData->pObjectTxt->nOpenWarp && pUnit->mode == 2)
        {
            D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
            D2UnitStrc* pTile = CUNIT_FindTileUnit(pRoom);
            if (pTile)
                return sub_000000014006C930(pRoom, pTile);

            D2ActiveRoomStrc** ppRooms = pRoom->ppRoomList;
            const unsigned int nRooms = pRoom->nNumRooms;
            for (unsigned int i = 0; i < nRooms; ++i)
            {
                if (ppRooms[i] != pRoom)
                {
                    pTile = CUNIT_FindTileUnit(ppRooms[i]);
                    if (pTile)
                        return sub_000000014006C930(ppRooms[i], pTile);
                }
            }
        }

        if (pUnit->pObjectData->pObjectTxt->nDoorName)
        {
            const int nMode = pUnit->mode;
            unsigned short wStringId = 0xC9B;
            if (nMode == 5 || nMode == 4)
                wStringId = 0xC9C;
            else if (nMode == 0)
                wStringId = 0xC99;
            else if (nMode == 6)
                wStringId = 0xC9D;
            return D2LANG_GetStringFromTblIndex(wStringId);
        }

        if (UNITS_IsShrine(pUnit))
            return D2LANG_GetStringFromTblIndex(static_cast<Record_140239E80*>(sub_0000000140239E80(pUnit))->wNameStr);

        if (pUnit->pObjectData->pObjectTxt->nLockable && (sub_0000000140236B10(pUnit) & 0x80))
            return D2LANG_GetStringFromTblIndex(0xCBE);

        return D2LANG_GetStringByName(StringView_1401A9400(pUnit->pObjectData->pObjectTxt->szName));
    }
    case 1:
    {
        const char* szName = sub_00000001400671E0(pUnit);
        if (!strlen(szName))
            return D2LANG_GetStringFromTblIndex(sub_00000001400670E0(nVersion, (short)pUnit->dwClassId)->wNameStr);
        return (void*)szName;
    }
    case 0:

        return nullptr;
    case 4:
        return D2LANG_GetStringFromTblIndex(sub_0000000140214DE0(nVersion, pUnit->dwClassId)->wNameStr);
    }
    return nullptr;
}

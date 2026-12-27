#include "D2Assert.h"

struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310

struct Unit;
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the parameters the caller really passes, and types of this unit

inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}

struct ItemData_1401DFAF0
{
    char unk0x00[0x55];
    unsigned char nInvPage;                 // 0x55
};

struct Path_1401DFAF0
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct StaticPath_1401DFAF0
{
    char unk0x00[0x10];
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};

struct Unit
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    ItemData_1401DFAF0* pItemData;          // 0x10
    char unk0x18[0x20];
    union
    {
        Path_1401DFAF0* pPath;              // 0x38
        StaticPath_1401DFAF0* pStaticPath;  // 0x38
    };
};

struct Settings_077F30
{
    char unk0x00[0x5C];
    unsigned char n5C;                      // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

struct InventoryGridWidget
{
    char unk0x00[0x5C4];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
    char unk0x5CC[0x64];
    unsigned char nPage;                    // 0x630
};

inline Unit* GetActiveUnit(const InventoryGridWidget* pWidget)
{
    Unit* pUnit = nullptr;
    if (pWidget->nUnitId != -1 || pWidget->nUnitType != 6)
        pUnit = CLIENT_FindUnit(pWidget->nUnitId, pWidget->nUnitType);
    return pUnit;
}

inline bool IsSettingOne()
{
    if (g_0000000141D22448)
        return g_0000000141D22448->n5C == 1;
    return false;
}

int sub_00000001402385C0(Unit* pUnit, unsigned char nForm, int bFlag);   // 0x00000001402385C0
extern bool g_0000000141DDF016;   // 0x0000000141DDF016
int sub_000000014023F460(void* pInventory, Unit* pItem, int nGrid, int* pX, int* pY, unsigned char nPage);   // 0x000000014023F460
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50
void sub_00000001400AE530(Unit* pUnit);   // 0x00000001400AE530
int sub_00000001400AC000(Unit* pUnit);   // 0x00000001400AC000
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
void UNITSND_PlayPlayerSpeech(Unit* pUnit, unsigned short nEvent);   // 0x000000014011E210

#pragma pack(push, 1)
struct ItemToContainerPacket_1401DFAF0
{
    unsigned char nHeader;                  // 0x00
    int nItemId;                            // 0x01
    int nContainerId;                       // 0x05
    int nInvPage;                           // 0x09
    int nContainerPos;                      // 0x0D
    int nGridPos;                           // 0x11
};
#pragma pack(pop)

inline int MAKEPOS(unsigned int nX, unsigned int nY)
{
    return (unsigned short)nX | (unsigned short)nY << 16;
}

inline int UNITS_GetX(const Unit* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nStaticX;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetY(const Unit* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nStaticY;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->wPosY;
        return 0;
    }
}

inline int UNITS_GetPos(const Unit* pUnit)
{
    int nY = UNITS_GetY(pUnit);
    int nX = UNITS_GetX(pUnit);
    return MAKEPOS(nX, nY);
}

inline unsigned char ITEMS_GetInvPage(const Unit* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->nInvPage;
    return 0xFF;
}

inline int UNITS_GetId(const Unit* pUnit)
{
    int nId = -1;
    if (pUnit)
        nId = pUnit->dwUnitId;
    return nId;
}

inline void CMSG_Send15(unsigned char nHeader, int nItemId, int nContainerId, int nInvPage, int nContainerPos, int nGridPos)
{
    ItemToContainerPacket_1401DFAF0 tPacket;
    tPacket.nHeader = nHeader;
    tPacket.nContainerId = nContainerId;
    tPacket.nContainerPos = nContainerPos;
    tPacket.nItemId = nItemId;
    tPacket.nInvPage = nInvPage;
    tPacket.nGridPos = nGridPos;
    sub_0000000140120D50(&tPacket, 21);
}

// Asks the server to put the held item into a container that lies in the grid; without room for it the player says so.
// 0x00000001401DFAF0
void sub_00000001401DFAF0(InventoryGridWidget* pWidget, void* pInventory, Unit* pItem, Unit* pContainer)
{
    int nX = 0;
    int nY = 0;
    int nItemId = -1;
    Unit* pUnit = GetActiveUnit(pWidget);
    int nRecord = sub_00000001402385C0(pUnit, 3, !IsSettingOne() ? 1 : 0);
    if (!g_0000000141DDF016 && sub_000000014023F460(pInventory, pItem, nRecord, &nX, &nY, 3))
    {
        int nGridPos = MAKEPOS(nX, nY);
        int nContainerPos = UNITS_GetPos(pContainer);
        int nInvPage = ITEMS_GetInvPage(pContainer);
        int nContainerId = UNITS_GetId(pContainer);
        if (pItem)
            nItemId = pItem->dwUnitId;
        CMSG_Send15(0x2A, nItemId, nContainerId, nInvPage, nContainerPos, nGridPos);
        sub_00000001400AE530(pItem);
        SOUNDINST_PlaySound(sub_00000001400AC000(pContainer), nullptr, nullptr, nullptr, false);
        return;
    }
    UNITSND_PlayPlayerSpeech(pUnit, 20);
}

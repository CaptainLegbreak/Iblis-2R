// Iblis-Codex: MONSTER_SetMonsterLight (Source/D2Client/UNIT/Monster.cpp).
#include "D2Assert.h"

struct Light_140097E80;
struct Unit
{
    int nType;                                  // 0x00
    int nClassId;                               // 0x04
    char unk0x08[0xA8 - 0x08];
    Light_140097E80* pLight;                    // 0xA8
    int nLight;                                 // 0xB0
    char unk0xB4[0x124 - 0xB4];
    unsigned int dwFlagEx;                      // 0x124
    char unk0x128[0x1BD - 0x128];
    unsigned char nVersion;                     // 0x1BD
};
struct Record_14006CAE0
{
    char unk0x00[0x87];
    unsigned char nAlign;                       // 0x87
};
struct Linked_14006CB50
{
    char unk0x00[0x11E];
    unsigned char nLightRadius;                 // 0x11E
    char nLightRed;                             // 0x11F
    char nLightGreen;                           // 0x120
    char nLightBlue;                            // 0x121
};
struct Level
{
    char unk0x00[0x1F8];
    int id;                                     // 0x1F8
};
struct RoomData
{
    char unk0x00[0x90];
    Level* level;                               // 0x90
};
struct D2UnitStrc;
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    RoomData* data;                             // 0x18
};
struct List_1400E42B0;
struct Owner_1400E42B0;

extern int g_0000000141EDB1E0;   // 0x0000000141EDB1E0
extern unsigned char g_0000000141EDB0F8[0x25];   // 0x0000000141EDB0F8

Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
List_1400E42B0* sub_0000000140097E80(Owner_1400E42B0* pOwner, int nKind, unsigned int nCount, char nArg3, char nFirst, char nSecond, char nThird);   // 0x0000000140097E80
void sub_0000000140098090(Light_140097E80* pLight);   // 0x0000000140098090
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char sub_00000001402990C0(Unit* pUnit);   // 0x00000001402990C0

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (pRoom)
        return pRoom->data->level->id;
    return 0;
}

inline int QUEST_IsActive(int nSlot)
{
    D2_ASSERT(g_0000000141EDB1E0);
    return g_0000000141EDB0F8[nSlot];
}

inline void CUNIT_SetLight(Unit* pUnit, Light_140097E80* pLight, int nLight)
{
    if (pUnit->pLight)
        sub_0000000140098090(pUnit->pLight);
    pUnit->pLight = pLight;
    pUnit->nLight = nLight;
}

// Gives a monster the light of its MonStats2 row, or of its unique modifiers when that is larger.
// 0x00000001400CDA60
void sub_00000001400CDA60(Unit* pUnit)
{
    if (!pUnit || pUnit->nType != 1)
        return;
    const unsigned char nVersion = pUnit->nVersion;
    Record_14006CAE0* pMonStats = sub_000000014006CAE0(nVersion, pUnit->nClassId);
    if (!pMonStats)
        return;
    Linked_14006CB50* pMonStats2 = sub_000000014006CB50(nVersion, pUnit->nClassId);
    if (!pMonStats2)
        return;
    unsigned char nLight = sub_00000001402990C0(pUnit);
    if (nLight < pMonStats2->nLightRadius)
        nLight = pMonStats2->nLightRadius;
    if (DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom((D2UnitStrc*)pUnit)) == 8 && QUEST_IsActive(1) && !(pUnit->dwFlagEx & 0x200000)
        && pMonStats->nAlign != 1 && pMonStats->nAlign != 2)
        nLight = 3;
    else if (!nLight)
        return;
    Light_140097E80* pLight = (Light_140097E80*)sub_0000000140097E80((Owner_1400E42B0*)pUnit, 0, nLight, (char)0xFF, pMonStats2->nLightRed, pMonStats2->nLightGreen, pMonStats2->nLightBlue);
    CUNIT_SetLight(pUnit, pLight, nLight);
}

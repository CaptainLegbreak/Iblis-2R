// Iblis-Codex: MONSTER_SetMonsterLight (Source/D2Client/UNIT/Monster.cpp).
#include "D2Assert.h"

struct Light_140087830;
struct Unit
{
    int nType;                                  // 0x00
    int nClassId;                               // 0x04
    char unk0x08[0xA8 - 0x08];
    Light_140087830* pLight;                    // 0xA8
    int nLight;                                 // 0xB0
    char unk0xB4[0x124 - 0xB4];
    unsigned int dwFlagEx;                      // 0x124
    char unk0x128[0x1BD - 0x128];
    unsigned char nVersion;                     // 0x1BD
};
struct Record_1400670E0
{
    char unk0x00[0x87];
    unsigned char nAlign;                       // 0x87
};
struct Linked_140067150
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
struct List_1400CCCA0;
struct Owner_1400CCCA0;

extern int g_0000000141DEBF78;   // 0x0000000141DEBF78
extern unsigned char g_0000000141EDB0F8[0x25];   // 0x0000000141EDB0F8

Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
List_1400CCCA0* sub_0000000140087830(Owner_1400CCCA0* pOwner, int nKind, unsigned int nCount, char nArg3, char nFirst, char nSecond, char nThird);   // 0x0000000140087830
void sub_0000000140087A40(Light_140087830* pLight);   // 0x0000000140087A40
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
unsigned char sub_00000001402513A0(Unit* pUnit);   // 0x00000001402513A0

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (pRoom)
        return pRoom->data->level->id;
    return 0;
}

inline int QUEST_IsActive(int nSlot)
{
    D2_ASSERT(g_0000000141DEBF78);
    return g_0000000141EDB0F8[nSlot];
}

inline void CUNIT_SetLight(Unit* pUnit, Light_140087830* pLight, int nLight)
{
    if (pUnit->pLight)
        sub_0000000140087A40(pUnit->pLight);
    pUnit->pLight = pLight;
    pUnit->nLight = nLight;
}

// Gives a monster the light of its MonStats2 row, or of its unique modifiers when that is larger.
// 0x00000001400B64D0
void sub_00000001400B64D0(Unit* pUnit)
{
    if (!pUnit || pUnit->nType != 1)
        return;
    const unsigned char nVersion = pUnit->nVersion;
    Record_1400670E0* pMonStats = sub_00000001400670E0(nVersion, pUnit->nClassId);
    if (!pMonStats)
        return;
    Linked_140067150* pMonStats2 = sub_0000000140067150(nVersion, pUnit->nClassId);
    if (!pMonStats2)
        return;
    unsigned char nLight = sub_00000001402513A0(pUnit);
    if (nLight < pMonStats2->nLightRadius)
        nLight = pMonStats2->nLightRadius;
    if (DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom((D2UnitStrc*)pUnit)) == 8 && QUEST_IsActive(1) && !(pUnit->dwFlagEx & 0x200000)
        && pMonStats->nAlign != 1 && pMonStats->nAlign != 2)
        nLight = 3;
    else if (!nLight)
        return;
    Light_140087830* pLight = (Light_140087830*)sub_0000000140087830((Owner_1400CCCA0*)pUnit, 0, nLight, (char)0xFF, pMonStats2->nLightRed, pMonStats2->nLightGreen, pMonStats2->nLightBlue);
    CUNIT_SetLight(pUnit, pLight, nLight);
}

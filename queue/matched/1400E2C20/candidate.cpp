#include <string.h>
#include "D2Assert.h"
struct Unit;
struct UnitHashTable_140067470;
struct QuestTimers_1400E2C20
{
    int aValues[5];                         // 0x00
};
#pragma pack(push, 1)
struct Packet_1400E2C20
{
    unsigned char nId;                      // 0x00
    unsigned short nEvent;                  // 0x01
    unsigned short aValues[6];              // 0x03
};
#pragma pack(pop)
extern bool g_0000000141DEBB3E;   // 0x0000000141DEBB3E
extern int g_0000000141DEBDE4;   // 0x0000000141DEBDE4
extern int g_0000000141DEBDE8;   // 0x0000000141DEBDE8
extern int g_0000000141DEBDEC;   // 0x0000000141DEBDEC
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern int g_0000000141DEBCF0;   // 0x0000000141DEBCF0
extern unsigned short g_0000000141DEBCFC;   // 0x0000000141DEBCFC
extern QuestTimers_1400E2C20 g_0000000141DEBF88;   // 0x0000000141DEBF88
extern int g_00000001418F93A4;   // 0x00000001418F93A4
extern int g_00000001418E5104;   // 0x00000001418E5104
extern int g_0000000141DD238C;   // 0x0000000141DD238C
extern UnitHashTable_140067470 g_0000000141DCF710;   // 0x0000000141DCF710
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs this unit declares it on its own view of the same types
void sub_0000000140166740();   // 0x0000000140166740
void sub_0000000140120330();   // 0x0000000140120330
void sub_0000000140075450();   // 0x0000000140075450

static __forceinline Unit* NPCMENU_GetNpc()
{
    if (!g_0000000141DEBCF0)
        return nullptr;
    return sub_0000000140067470(&g_0000000141DCF710, g_0000000141DEBCEC & 0x7F, g_0000000141DEBCEC, 1);
}
static __forceinline void NPCMENU_OnQuestEvent(const Packet_1400E2C20* pPacket)
{
    if (pPacket->nEvent == 3 && NPCMENU_GetNpc())
        g_0000000141DEBCFC = pPacket->nEvent;
}
static __forceinline void PROGRESSION_SetPlace(const Packet_1400E2C20* pPacket)
{
    if (pPacket->nEvent == 1)
    {
        g_0000000141DEBDE8 = pPacket->aValues[0];
        g_0000000141DEBDEC = pPacket->aValues[1];
        g_0000000141DEBDE4 = pPacket->aValues[2];
    }
}
static __forceinline void SetTimers(const int* pValues)
{
    g_0000000141DEBF88 = *(const QuestTimers_1400E2C20*)pValues;
    g_00000001418F93A4 = 0;
}
static __forceinline void QUEST_HandleEvent(const Packet_1400E2C20* pPacket)
{
    switch (pPacket->nEvent)
    {
    case 36:
        g_0000000141DEBB3E = true;
        break;
    case 2:
        sub_0000000140166740();
        break;
    case 1:
        PROGRESSION_SetPlace(pPacket);
        break;
    case 3:
        NPCMENU_OnQuestEvent(pPacket);
        break;
    case 6:
        NPCMENU_OnQuestEvent(pPacket);
        break;
    case 4:
    {
        int aValues[5];
        for (int i = 0; i < 5; ++i)
            aValues[i] = pPacket->aValues[i];
        SetTimers(aValues);
        break;
    }
    case 23:
        sub_0000000140120330();
        g_00000001418E5104 = 0;
        g_0000000141DD238C = 1;
        sub_0000000140075450();
        break;
    }
}

// The packet with an event of a quest.
// 0x00000001400E2C20
void sub_00000001400E2C20(const void* pData)
{
    Packet_1400E2C20 tPacket;
    memcpy(&tPacket, pData, sizeof(tPacket));
    // The Debug build has this loop over the six values too, with nothing left in it.
    for (int i = 0; i < sizeof(tPacket.aValues) / sizeof(tPacket.aValues[0]); ++i)
        ;
    QUEST_HandleEvent(&tPacket);
}

#include "D2Assert.h"
struct D2DataTablesStrc
{
    char unk0x00[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct UnitEvent
{
    unsigned char type;                    // 0x00
    char pad01[0x17];
    int nSkillId;                              // 0x18
    char pad1C[0x1C];
    UnitEvent* pNext;                       // 0x38
};
struct Unit
{
    char pad000[0x12C];
    int nTargetIndex;                            // 0x12C
    char pad130[0x18];
    UnitEvent* events;                     // 0x148
};
struct D2GameStrc
{
    char pad000[0x106];
    unsigned char nVersion;                 // 0x106
    char pad107[0x69];
    int nFrame;                             // 0x170
};
struct Record_1401B7560;
struct SkillRecord_14037AD80
{
    char pad00[0x24];
    unsigned char aFlags[4];                // 0x24
    char pad28[0x78];
    short nAuraState;                       // 0xA0
    char padA2[0xDE];
    int nPeriodCalc;                        // 0x180
};
struct Object_1401B5340;
struct Game;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkill, int nLevel);   // 0x000000014028D240
void EVENT_SetEvent(Game* pGame, Unit* pUnit, int nEvent, unsigned int nFrame, int nSkillId, int nSkill, int nExtra);   // 0x00000001402EC310
void sub_00000001403660C0(Game* pGame, Unit* pUnit, int nSkillId, int nLevel, int a5, int a6, int a7);   // 0x00000001403660C0

// The flags are read as whole numbers from the byte that holds the bit.
inline int TestFlag(const unsigned char* pFlags, int nFlag) { return *reinterpret_cast<const int*>(pFlags + (nFlag >> 3)) & (1 << (nFlag & 7)); }
inline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline void DeleteEvent(D2GameStrc* pGame, Unit* pUnit, int type, int nSkillId)
{
    UnitEvent* pEvent = pUnit->events;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == type && (nSkillId == 0 || pEvent->nSkillId == nSkillId))
            sub_00000001402EB5B0(pGame, pEvent);
        pEvent = pNext;
    }
}
inline int GetNextFrame(D2GameStrc* pGame, Unit* pUnit, SkillRecord_14037AD80* pSkill, int nSkill, int nLevel)
{
    int nPeriod = sub_000000014028D240(pGame->nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkill->nPeriodCalc, nSkill, nLevel);
    nPeriod = nPeriod > 5 ? nPeriod : 5;
    const int nFrame = pGame->nFrame + nPeriod - 1;
    return nFrame - nFrame % nPeriod + 1;
}

// Starts an aura that comes from an item: its first pulse at the next frame that its period divides.
// 0x000000014037AD80
void sub_000000014037AD80(D2GameStrc* pGame, Unit* pUnit, int nItemGuid, int nSkill, int nLevel, int nTargetIndex)
{
    if (!pUnit)
        return;
    SkillRecord_14037AD80* pSkill = reinterpret_cast<SkillRecord_14037AD80*>(sub_0000000140067390(pGame->nVersion, nSkill));
    if (!pSkill)
        return;
    if (!TestFlag(pSkill->aFlags, 5))
        return;
    if (pSkill->nAuraState < 0 || pSkill->nAuraState >= GetTables(pGame->nVersion)->nStatesTxtRecordCount)
        return;
    DeleteEvent(pGame, pUnit, 9, nItemGuid);
    const int nFrame = GetNextFrame(pGame, pUnit, pSkill, nSkill, nLevel);
    EVENT_SetEvent(reinterpret_cast<Game*>(pGame), pUnit, 9, nFrame, nItemGuid, nSkill, nTargetIndex);
    if (TestFlag(pSkill->aFlags, 15))
    {
        const int nOldCastId = pUnit->nTargetIndex;
        pUnit->nTargetIndex = nTargetIndex;
        sub_00000001403660C0(reinterpret_cast<Game*>(pGame), pUnit, nSkill, nLevel, 1, 1, 0);
        pUnit->nTargetIndex = nOldCastId;
    }
}

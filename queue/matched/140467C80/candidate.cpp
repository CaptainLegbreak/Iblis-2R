#include "D2Assert.h"
struct Game;
struct Unit;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x170 - 0x107];
    int nGameFrame;                         // 0x170
};
struct Event_14046A180
{
    int nType;                              // 0x00
    int nParam1;                            // 0x04
    int nParam2;                            // 0x08
};
struct EventList_14046A180
{
    int nCount;                             // 0x00
    Event_14046A180* pEvents;               // 0x08
};
struct Data_14046A180
{
    char unk0x00[0x44];
    int nNextEvent;                         // 0x44
    int nLastFrame;                         // 0x48
    char unk0x4C[0x78 - 0x4C];
    EventList_14046A180* pEventList;        // 0x78
};
struct Args_14046A180
{
    Data_14046A180* pData;                  // 0x00
};
struct D2DataTablesStrc
{
    char unk0x0000[0x11B8];
    int nRecords_11E8;                      // 0x11F0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct Record_1400670E0
{
    char unk0x000[0x1C4];
    short nSkill[8];                        // 0x1C4
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}
// Uses the monster's first skill on the next spot of its list, one spot a call; starts over once 700 frames have passed since the last.
// 0x0000000140467C80
int sub_0000000140467C80(D2GameStrc* pGame, D2UnitStrc* pUnit, Args_14046A180* pArgs)
{
    Data_14046A180* pData = pArgs->pData;
    if (pData->pEventList && pData->nNextEvent < pData->pEventList->nCount)
    {
        Record_1400670E0* pRecord = sub_00000001400670E0(pGame->nVersion, UNITS_GetClassId(pUnit));
        if (!pRecord)
            return 0;
        const int nSkillId = pRecord->nSkill[0];
        if (nSkillId < 0 || nSkillId >= DATATBLS_GetDataTables(pGame->nVersion)->nRecords_11E8)
            return 0;
        const Event_14046A180* pEvent = &pData->pEventList->pEvents[pData->nNextEvent];
        UseSkill((Game*)pGame, (Unit*)pUnit, 4, nSkillId, nullptr, pEvent->nParam1, pEvent->nParam2, 0);
        ++pData->nNextEvent;
        pData->nLastFrame = pGame->nGameFrame;
        return 1;
    }
    int nFrames = pGame->nGameFrame - pData->nLastFrame;
    if (nFrames < 0)
        nFrames = -nFrames;
    if (nFrames > 700)
        pData->nNextEvent = 0;
    return 0;
}

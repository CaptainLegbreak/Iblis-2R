import os
VA=os.environ['VA_']; LIMIT=2500
if VA=='1404B3780':
    HEAD='''#include "D2Assert.h"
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
struct Event_1404B5D90
{
    int nType;                              // 0x00
    int nParam1;                            // 0x04
    int nParam2;                            // 0x08
};
struct EventList_1404B5D90
{
    int nCount;                             // 0x00
    Event_1404B5D90* pEvents;               // 0x08
};
struct Data_1404B5D90
{
    char unk0x00[0x44];
    int nNextEvent;                         // 0x44
    int nLastFrame;                         // 0x48
    char unk0x4C[0x78 - 0x4C];
    EventList_1404B5D90* pEventList;        // 0x78
};
struct Args_1404B5D90
{
    Data_1404B5D90* pData;                  // 0x00
};
struct D2DataTablesStrc
{
    char unk0x0000[0x11F0];
    int nRecords_11E8;                      // 0x11F0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct Record_14006CAE0
{
    char unk0x000[0x1C4];
    short nSkill[8];                        // 0x1C4
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
'''
    BODY='''inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
@CI@
}
// Uses the monster's first skill on the next spot of its list, one spot a call; starts over once 700 frames have passed since the last.
// @VA@
int Do(D2GameStrc* pGame, D2UnitStrc* pUnit, Args_1404B5D90* pArgs)
{
    Data_1404B5D90* pData = pArgs->pData;
    if (pData->pEventList && pData->nNextEvent < pData->pEventList->nCount)
    {
        Record_14006CAE0* pRecord = sub_000000014006CAE0(pGame->nVersion, UNITS_GetClassId(pUnit));
        if (!pRecord)
            return 0;
        const int nSkillId = pRecord->nSkill[0];
        if (nSkillId < 0 || nSkillId >= DATATBLS_GetDataTables(pGame->nVersion)->nRecords_11E8)
            return 0;
        @EV@
        ++pData->nNextEvent;
        pData->nLastFrame = pGame->nGameFrame;
        return 1;
    }
    @AB@
        pData->nNextEvent = 0;
    return 0;
}
'''
    AX=dict(CI=['    if (!pUnit)\n        return -1;\n    return pUnit->dwClassId;','    return pUnit ? pUnit->dwClassId : -1;'],
     EV=['const int nIndex = pData->nNextEvent;\n        UseSkill((Game*)pGame, (Unit*)pUnit, 4, nSkillId, nullptr, pData->pEventList->pEvents[nIndex].nParam1, pData->pEventList->pEvents[nIndex].nParam2, 0);','const Event_1404B5D90* pEvent = &pData->pEventList->pEvents[pData->nNextEvent];\n        UseSkill((Game*)pGame, (Unit*)pUnit, 4, nSkillId, nullptr, pEvent->nParam1, pEvent->nParam2, 0);'],
     AB=['if ((pGame->nGameFrame - pData->nLastFrame >= 0 ? pGame->nGameFrame - pData->nLastFrame : pData->nLastFrame - pGame->nGameFrame) > 700)','int nFrames = pGame->nGameFrame - pData->nLastFrame;\n    if (nFrames < 0)\n        nFrames = -nFrames;\n    if (nFrames > 700)','const int nFrames = pGame->nGameFrame - pData->nLastFrame;\n    if ((nFrames >= 0 ? nFrames : -nFrames) > 700)'])

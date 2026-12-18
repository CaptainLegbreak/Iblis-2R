// 0x0000000140439500  Source/D2Game/Skills/Skills.cpp
// Server twin of 0x140217B90: a timed state 185 lasting at least the unit's record's +0x50 frames, scheduled
// through 0x140339E60 with the 0x14043AC00 callback; the unit's event 12 for it is set (deleted first when the result is 1).

struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2Record0FCFC0
{
    char _unk0x00[0x50];
    int n50;                                         // +0x50
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2Record0FCFC0* sub_00000001400FCFC0(unsigned char nDataSet, int nClassId);   // 0x00000001400FCFC0
void sub_000000014043AC00(D2UnitStrc* pUnit, int nParam);   // 0x000000014043AC00
int sub_0000000140339E60(D2UnitStrc* pUnit, int nFrame, int nParam, void (*pfCallback)(D2UnitStrc*, int));   // 0x0000000140339E60
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nCustomId);   // 0x000000014048B890
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame);   // 0x00000001402F7AB0

// 0x0000000140439500
void sub_0000000140439500(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames, int nParam)
{
#line 2015 "D2Game\\src\\Skills\\Skills.cpp"
    const D2Record0FCFC0* pRecord = sub_00000001400FCFC0(pGame->nDataSet, UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__));
    if (pRecord && pRecord->n50 > nFrames)
    {
        nFrames = pRecord->n50;
    }

    nFrames += pGame->dwGameFrame;
    const int nResult = sub_0000000140339E60(pUnit, nFrames, nParam, sub_000000014043AC00);
    if (!nResult)
    {
        return;
    }

    if (nResult == 1)
    {
        EVENT_DeleteEvent(pGame, pUnit, 12, 185);
    }

    EVENT_SetEvent(pGame, pUnit, 12, nFrames, 185, 0, 0);

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 185);
    if (pStatList)
    {
        STATLIST_SetExpireFrame(pStatList, nFrames);
    }
}

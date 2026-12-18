// 0x0000000140460560  D2Game\src\Missiles\MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvHit35_OrbMist (1.14d 0x005ABEE0). D2R reads the object's mode and class id
// through accessors.
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2ObjectsTxt
{
    char _unk0x00[0x9C];
    unsigned int dwFrameCnt1;                        // +0x9C
};

int sub_00000001403BC0A0(D2UnitStrc* pMissile);   // 0x00000001403BC0A0
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void sub_00000001402F0530(D2ActiveRoomStrc* pRoom, int bSet);   // 0x00000001402F0530
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720

// 0x0000000140460560
int sub_0000000140460560(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        return 0;
    }

    D2UnitStrc* pObject = SUNIT_GetServerUnit(pGame, 2, sub_00000001403BC0A0(pMissile));
    if (!pObject)
    {
        return 0;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pObject);
    if (pRoom)
    {
        sub_00000001402F0530(pRoom, 1);
    }

    if (UNITS_GetUnitMode(pObject) == 0)
    {
        UNITS_ChangeAnimMode(pObject, 1);
#line 5211 "D2Game\\src\\Missiles\\MissMode.cpp"
        const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pObject, __FILE__, __LINE__));
        if (pObjectsTxtRecord)
        {
            EVENT_SetEvent(pGame, pObject, 1, pGame->dwGameFrame + (pObjectsTxtRecord->dwFrameCnt1 >> 8), 0, 0, 0);
        }
    }

    return 1;
}

// 0x0000000140590960  Source/D2Game/Objects/ObjMode.cpp
// Object operate function 68 (Iblis-Codex OBJECTS_OperateFunction68_EvilUrn): the urn drops its treasure, opens,
// and with the record's chance spawns a unique pack of the first walking monster of the area, then springs its
// trap. Adapted from Iblis-Codex; D2R tests the monster through the CmnAccess.h getter (with its assert).
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2SeedStrc;
struct D2MonsterRegionListStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
    char _unk0x174[0x5C];
    D2MonsterRegionListStrc* pMonsterRegions;        // +0x1D0
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    unsigned int dwFrameCnt[8];                      // +0x98
    char _unk0xB8[0x8C];
    unsigned int dwParm7;                            // +0x144
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    D2SeedStrc* pSeed;                               // +0x18
    int nObjectIdx;                                  // +0x20
};

struct D2MonStats2Txt
{
    char _unk0x00[0xF0];
    unsigned char nModeFlagsF0;                      // +0xF0
};

struct D2MonRegDataStrc
{
    short nMonHcIdx;                                 // +0x00
    char _unk0x02[0x32];
};

struct D2MonsterRegionStrc
{
    char _unk0x00[0x10];
    unsigned char nMonCount;                         // +0x10
    char _unk0x11[0x3];
    D2MonRegDataStrc pMonData[13];                   // +0x14

    D2MonRegDataStrc* begin() { return pMonData; }
    D2MonRegDataStrc* end() { return pMonData + nMonCount; }
};

extern const unsigned int gdwBitMasks[32]; // 0x0000000141D996D0

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2UnitStrc* sub_00000001405930B0(D2ObjOperateFnStrc* pOp, int nQuality);   // 0x00000001405930B0
// iblis: differs the urn tests the dropped item (rax) the function returns
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
D2MonsterRegionStrc* sub_0000000140508740(D2MonsterRegionListStrc* pList, int nLevelId);   // 0x0000000140508740
const D2MonStats2Txt* DATATBLS_GetMonStats2TxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400975B0
D2UnitStrc* sub_0000000140499880(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pCoords, int nMonsterId, int nArg5, short nArg6, short nArg7, int nArg8, short nArg9);   // 0x0000000140499880
char sub_000000014034AD40(D2UnitStrc* pUnit);   // 0x000000014034AD40
void sub_0000000140594630(D2ObjOperateFnStrc* pOp, unsigned char nTrap);   // 0x0000000140594630

__forceinline unsigned int MONSTERS_TestModeFlag2(unsigned char nDataSet, int nMonsterId)
{
    const D2MonStats2Txt* ptStatsEx = DATATBLS_GetMonStats2TxtRecord(nDataSet, nMonsterId);
    if (!ptStatsEx)
    {
        if ([](...) -> bool
        {
#line 841 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: ptStatsEx" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();

        return 0;
    }

    return ptStatsEx->nModeFlagsF0 & gdwBitMasks[2];
}

// 0x0000000140590960
int OBJECTS_OperateFunction68_EvilUrn(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    if (sub_00000001405930B0(pOp, 0))
    {
        UNITS_ChangeAnimMode(pOp->hObject, 1);
        const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx);
        EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, (pObjectsTxtRecord->dwFrameCnt[1] >> 8) + pOp->pGame->dwGameFrame + 1, 0, 0, 0);
        if (static_cast<unsigned int>(SEED_RollLimitedRandomNumber(pOp->pSeed, 255)) <= pObjectsTxtRecord->dwParm7)
        {
            const int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pOp->hObject));
            D2MonsterRegionStrc* pMonsterRegion = sub_0000000140508740(pOp->pGame->pMonsterRegions, nLevelId);
            for (D2MonRegDataStrc& tMonData : *pMonsterRegion)
            {
                if (MONSTERS_TestModeFlag2(pOp->pGame->nDataSet, tMonData.nMonHcIdx))
                {
                    const int nMonsterId = tMonData.nMonHcIdx;
                    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pOp->hObject);
                    sub_0000000140499880(pOp->pGame, pRoom, nullptr, nMonsterId, 1, 0, 0, 1, 0);
                    break;
                }
            }
        }

        sub_0000000140594630(pOp, sub_000000014034AD40(pOp->hObject) & 0x7F);
    }

    return 1;
}

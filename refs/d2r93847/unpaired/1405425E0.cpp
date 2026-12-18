// 0x00000001405425E0  Source/D2Game/Monster/Monster.cpp
// Based on Iblis-Codex MONSTER_SetVelocityAndPosition (Source/D2Game/MONSTER/Monster.cpp): sets the monster's path
// velocity from monstats, updates its animation rate and moves it to the position through a mode change in its
// current mode. D2R reads the mode and class through the unit accessors and checks no pointer.
struct D2UnitStrc;
struct D2DynamicPathStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MonStatsTxt
{
    char _unk0x00[0x68];
    short nVelocity;                                 // +0x68
};

struct D2MonsterModeEvent
{
    D2UnitStrc* pUnit;                               // +0x00
    void* pUnk08;                                    // +0x08
    void* pUnk10;                                    // +0x10
    int nX;                                          // +0x18
    int nY;                                          // +0x1C
    void* pUnk20;                                    // +0x20
    void* pUnk28;                                    // +0x28
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void PATH_SetVelocity(D2DynamicPathStrc* pPath, int nVelocity, const char* szFile, int nLine);   // 0x0000000140342AE0
// iblis: differs D2R passes the caller's file and line (r8, r9) as PATH_SetVelocity's third and fourth arguments
void sub_0000000140350B40(D2UnitStrc* pUnit, const char* szFile, int nLine);                   // 0x0000000140350B40
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent);  // 0x00000001404471E0
void sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue);   // 0x00000001404475C0

// 0x00000001405425E0
void MONSTER_SetVelocityAndPosition(D2GameStrc* pGame, D2UnitStrc* pMonster, int nX, int nY, int bUnusedSkipRoomUpdate)
{
    const int nAnimMode = UNITS_GetUnitMode(pMonster);
#line 518 "D2Game\\src\\Monster\\Monster.cpp"
    const D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(pGame->nDataSet, (short)UNITS_GetUnitClassId(pMonster, __FILE__, __LINE__));

    const int nVelocity = pMonStatsTxtRecord->nVelocity << 8;
    D2DynamicPathStrc* pPath = sub_000000014034AE80(pMonster);
#line 519 "D2Game\\src\\Monster\\Monster.cpp"
    PATH_SetVelocity(pPath, nVelocity, __FILE__, __LINE__);
#line 520 "D2Game\\src\\Monster\\Monster.cpp"
    sub_0000000140350B40(pMonster, __FILE__, __LINE__);

    D2MonsterModeEvent modeChange;
    sub_00000001404471E0_InitModeEvent(pMonster, nAnimMode, &modeChange);
    modeChange.nX = nX;
    modeChange.nY = nY;
    sub_00000001404475C0_SetMode(pGame, &modeChange, 1);
}

// 0x00000001405EB550  Source/D2Game/Quests/a3q5.cpp
// Based on Iblis-Codex OBJECTS_InitFunction60_CompellingOrb (Source/D2Game/QUESTS/a3q5.cpp): the orb object opens once
// smashed; the Compelling Orb monster (366) is spawned once and recorded in the quest. In D2R the quest's extra data
// sits inside the quest object at +0x20, and the spawned orb gets 0x14034F010(orb, 1) before the null check.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2ObjInitFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pObject;                             // +0x08
    D2ActiveRoomStrc* pRoom;                         // +0x10
    char _unk0x18[0x10];
    int nX;                                          // +0x28
    int nY;                                          // +0x2C
};

struct D2Act3Quest5Strc
{
    char _unk0x00[0xC];
    unsigned char bOrbSmashed;                       // +0x0C
    char _unk0x0D[0x1B];
    unsigned char bCompellingOrbSpawned;             // +0x28
    char _unk0x29[0x3];
    int nCompellingOrbGUID;                          // +0x2C
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    D2Act3Quest5Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
D2UnitStrc* MONSTERSPAWN_SpawnAtCoordinates(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, short nFlags);   // 0x0000000140492AA0
void sub_000000014034F010(D2UnitStrc* pUnit, int nValue);   // 0x000000014034F010
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330

// 0x00000001405EB550
void OBJECTS_InitFunction60_CompellingOrb(D2ObjInitFnStrc* pOp)
{
    D2Act3Quest5Strc* pQuestDataEx = &QUESTS_GetQuestData(pOp->pGame, 19)->tQuestDataEx;
    if (pQuestDataEx->bOrbSmashed)
    {
        UNITS_ChangeAnimMode(pOp->pObject, 2);
    }

    if (pQuestDataEx->bCompellingOrbSpawned)
    {
        return;
    }

    D2UnitStrc* pCompellingOrb = MONSTERSPAWN_SpawnAtCoordinates(pOp->pGame, pOp->pRoom, pOp->nX, pOp->nY, 366, 1, 0);
    sub_000000014034F010(pCompellingOrb, 1);
    if (!pCompellingOrb)
    {
        return;
    }

#line 827 "D2Game\\src\\Quests\\a3q5.cpp"
    pQuestDataEx->nCompellingOrbGUID = UNITS_GetUnitId(pCompellingOrb, __FILE__, __LINE__);
    pQuestDataEx->bCompellingOrbSpawned = 1;
}

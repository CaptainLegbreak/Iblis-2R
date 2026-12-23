from atom import w,W
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='1404665B0'; s=open('/home/claude/iblis-2r/queue/matched/140467800/candidate.cpp').read().replace('140467800',v)
s=rep(s,"struct D2UnitStrc\n{","""// What a player's own data holds of the unit it points at.
struct PlayerData_1404665B0
{
    char p000[0x1D8];
    int nTargetId;                          // 0x1D8
    int nTargetType;                        // 0x1DC
};
struct Path_1404665B0
{
    char p00[0x70];
    D2UnitStrc* pTarget;                    // 0x70
};
struct D2UnitStrc
{""")
s=rep(s,"    void* pData;                            // 0x010\n    char p018[0x10C];\n","    void* pData;                            // 0x010\n    char p018[0x20];\n    Path_1404665B0* pPath;                  // 0x038\n    char p040[0xE4];\n")
s=rep(s,"void sub_00000001404367B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001404367B0\n","""struct Unit;
void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
// iblis: differs the game and unit types go by the names of this unit
struct Record_14006CAE0
{
    char p000[0x1C4];
    short nSkill;                           // 0x1C4
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
void sub_000000014028FEF0(void* pUnit, int nSkill, unsigned char nLevel, unsigned char nFlag, int nUnused);   // 0x000000014028FEF0
""")
s=rep(s,"int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750\n","")
s=rep(s,"""        int nX;
        int nY;
        if (!sub_00000001403B4750(pGame, pUnit, &nX, &nY))
            return 0;
""","")
i=s.index("inline int GetNode("); j=s.index("// Makes the skill's pet")
s=s[:i]+'''inline int GetOwnerId(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwOwnerGUID : -1; }
inline D2UnitStrc* GetTarget(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    Path_1404665B0* pPath = pUnit->pPath;
    if (!pPath)
        return nullptr;
    return pPath->pTarget != pUnit ? pPath->pTarget : nullptr;
}
inline void SetTargetId(D2UnitStrc* pUnit, int nId)
{
    if (nId != -1 && pUnit->dwUnitType == 0)
    {
        PlayerData_1404665B0* pData = (PlayerData_1404665B0*)pUnit->pData;
        if (pData)
            pData->nTargetId = nId;
    }
}
inline void SetTargetType(D2UnitStrc* pUnit, int nType)
{
    if (pUnit->dwUnitType == 0)
    {
        PlayerData_1404665B0* pData = (PlayerData_1404665B0*)pUnit->pData;
        if (pData)
            pData->nTargetType = nType;
    }
}

'''+s[j:]
s=rep(s,"// Makes the skill's pet where the unit aims, with the unit as its owner, and gives it the skill's levels.","// Makes the skill's pet with the unit as its owner, gives it the skill's levels and the owner's target, and the skill of its kind.")
s=rep(s,"        sub_00000001404367B0(pGame, pPet, nullptr, GetNode(pUnit));\n","        pPet->dwFlagEx &= ~4u;\n        sub_0000000140254410((Unit*)pPet, 74, 0, 0);\n")
s=rep(s,"""nSkill, nLevel, pUnit->dwOwnerGUID, 0);
        return 1;""","""nSkill, nLevel, GetOwnerId(pUnit), 0);
        sub_0000000140378760(pGame, pUnit);
        D2UnitStrc* pTarget = GetTarget(pUnit);
        if (pTarget)
        {
            SetTargetId(pUnit, pTarget->id);
            SetTargetType(pUnit, pTarget->dwUnitType);
        }
        Record_14006CAE0* pMonster = sub_000000014006CAE0(pGame->nItemsTxtVersion, nMonster);
        if (pMonster)
            sub_000000014028FEF0(pPet, pMonster->nSkill, nLevel, 0, 0);
        return 1;""")
w(v,'a0',s)

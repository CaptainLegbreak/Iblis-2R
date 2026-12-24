from atom import w,W
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='14041AE50'; s=open('/home/claude/iblis-2r/queue/matched/14041C0A0/candidate.cpp').read().replace('14041C0A0',v)
s=rep(s,"struct D2UnitStrc\n{","""// What a player's own data holds of the unit it points at.
struct PlayerData_14041AE50
{
    char p000[0x1D8];
    int nTargetId;                          // 0x1D8
    int nTargetType;                        // 0x1DC
};
struct Path_14041AE50
{
    char p00[0x70];
    D2UnitStrc* pTarget;                    // 0x70
};
struct D2UnitStrc
{""")
s=rep(s,"    void* pData;                            // 0x010\n    char p018[0x10C];\n","    void* pData;                            // 0x010\n    char p018[0x20];\n    Path_14041AE50* pPath;                  // 0x038\n    char p040[0xE4];\n")
s=rep(s,"void sub_00000001403EAB20(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001403EAB20\n","""struct Unit;
void sub_000000014020E5D0(Unit* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
// iblis: differs the game and unit types go by the names of this unit
struct Record_1400670E0
{
    char p000[0x1C4];
    short nSkill;                           // 0x1C4
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
void sub_0000000140248F70(void* pUnit, int nSkill, unsigned char nLevel, unsigned char nFlag, int nUnused);   // 0x0000000140248F70
""")
s=rep(s,"int sub_0000000140368A20(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140368A20\n","")
s=rep(s,"""        int nX;
        int nY;
        if (!sub_0000000140368A20(pGame, pUnit, &nX, &nY))
            return 0;
""","")
i=s.index("inline int GetNode("); j=s.index("// Makes the skill's pet")
s=s[:i]+'''inline int GetOwnerId(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwOwnerGUID : -1; }
inline D2UnitStrc* GetTarget(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    Path_14041AE50* pPath = pUnit->pPath;
    if (!pPath)
        return nullptr;
    return pPath->pTarget != pUnit ? pPath->pTarget : nullptr;
}
inline void SetTargetId(D2UnitStrc* pUnit, int nId)
{
    if (nId != -1 && pUnit->dwUnitType == 0)
    {
        PlayerData_14041AE50* pData = (PlayerData_14041AE50*)pUnit->pData;
        if (pData)
            pData->nTargetId = nId;
    }
}
inline void SetTargetType(D2UnitStrc* pUnit, int nType)
{
    if (pUnit->dwUnitType == 0)
    {
        PlayerData_14041AE50* pData = (PlayerData_14041AE50*)pUnit->pData;
        if (pData)
            pData->nTargetType = nType;
    }
}

'''+s[j:]
s=rep(s,"// Makes the skill's pet where the unit aims, with the unit as its owner, and gives it the skill's levels.","// Makes the skill's pet with the unit as its owner, gives it the skill's levels and the owner's target, and the skill of its kind.")
s=rep(s,"        sub_00000001403EAB20(pGame, pPet, nullptr, GetNode(pUnit));\n","        pPet->dwFlagEx &= ~4u;\n        sub_000000014020E5D0((Unit*)pPet, 74, 0, 0);\n")
s=rep(s,"""nSkill, nLevel, pUnit->dwOwnerGUID, 0);
        return 1;""","""nSkill, nLevel, GetOwnerId(pUnit), 0);
        sub_000000014032D070(pGame, pUnit);
        D2UnitStrc* pTarget = GetTarget(pUnit);
        if (pTarget)
        {
            SetTargetId(pUnit, pTarget->id);
            SetTargetType(pUnit, pTarget->dwUnitType);
        }
        Record_1400670E0* pMonster = sub_00000001400670E0(pGame->nItemsTxtVersion, nMonster);
        if (pMonster)
            sub_0000000140248F70(pPet, pMonster->nSkill, nLevel, 0, 0);
        return 1;""")
w(v,'a0',s)

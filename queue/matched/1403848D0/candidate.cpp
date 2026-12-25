struct Array_000000014009C390
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    unsigned long long size() const { return nCount; }
    unsigned long long capacity() const { return nCapacity; }
    int* begin() { return pData; }
    int* end() { return pData + nCount; }
    void push_back(const int& nItem);
};
struct D2GameStrc;
struct D2UnitStrc;
struct D2SkillRecordStrc
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillRecordStrc* pSkillsTxt;             // 0x00
    D2SkillStrc* pNext;                     // 0x08
    char unk0x10[0x28];
    void (*pfnDone)(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x38
    int nLevel;                             // 0x40
    char unk0x44[8];
    int nOwnerGUID;                         // 0x4C
    char unk0x50[4];
    int nCharges;                           // 0x54
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;                    // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    char unk0x010[0x100 - 0x10];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
};

struct D2GameStrc
{
    char unk0x00000[0x176B0];
    Array_000000014009C390 tUnitIds;        // 0x176B0
};
struct D2MonStats_1403848D0
{
    char unk0x000[0x1C4];
    short aSkills[8];                       // 0x1C4
};
struct D2AiParam_1403848D0
{
    char unk0x00[0x28];
    D2MonStats_1403848D0* pMonStats;        // 0x28
};

void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
void sub_0000000140384830(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140384830
void sub_000000014009C760(Array_000000014009C390* pThis, unsigned long long nRequired);   // 0x000000014009C760

inline const int* AddressOf(const int& n) { return &n; }
template <class T, class U> inline void Construct(T* pWhere, U&& tValue)
{
    *pWhere = tValue;
}

inline void Array_000000014009C390::push_back(const int& nItem)
{
    const unsigned long long nIndex = &nItem - pData;
    if (nCount == capacity())
        sub_000000014009C760(this, capacity() + 1);
    int* pNew = pData + nCount;
    if (static_cast<unsigned long long>(nIndex) < nCount)
        Construct(pNew, static_cast<int&&>(pData[nIndex]));
    else
        Construct(pNew, nItem);
    nCount = nCount + 1;
}

inline int UNITS_CheckFlagEx(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (!pUnit)
        return 0;
    return (pUnit->dwFlagEx & nFlag) != 0;
}

inline int UNITS_CheckSecondaryFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (!pUnit)
        return 0;
    return (pUnit->secondaryFlags & nFlag) != 0;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int UNITS_GetMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}

inline void UNITS_SetFlagEx(D2UnitStrc* pUnit, unsigned int nFlag, int bSet)
{
    if (!pUnit)
        return;
    if (bSet)
        pUnit->dwFlagEx |= nFlag;
    else
        pUnit->dwFlagEx &= ~nFlag;
}

inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (UNITS_CheckFlagEx(pUnit, 0x10000))
        return 1;
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
        switch (UNITS_GetMode(pUnit))
        {
        case 0:
        case 0x11:
            return 1;
        }
        return 0;
    case 1:
        switch (UNITS_GetMode(pUnit))
        {
        case 0:
        case 0xC:
            return 1;
        }
        return 0;
    }
    if (UNITS_CheckSecondaryFlag(pUnit, 0x4000000))
        return 1;
    return 0;
}

inline int UNITS_GetUnitId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

// The skill's highest level that isn't bound to an item's charges, one of the unit's own before one an item gives.
inline D2SkillStrc* SKILLS_GetHighestLevelSkill(D2UnitStrc* pUnit, int nSkillId, bool bCharges)
{
    D2SkillListStrc* pList = pUnit->pSkills;
    if (!pList)
        return nullptr;
    D2SkillStrc* pSkill = pList->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pBest = nullptr;
    for (; pSkill; pSkill = pSkill->pNext)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && (bCharges || !pSkill->nCharges))
        {
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGUID != -1 && pSkill->nLevel > pBest->nLevel)
                pBest = pSkill;
        }
    }
    return pBest;
}

inline int* Find(int* pFirstSkill, int* const pLast, const int& nItem)
{
    if (pFirstSkill != pLast)
    {
        do
        {
            if (*pFirstSkill == nItem)
                break;
            ++pFirstSkill;
        } while (pFirstSkill != pLast);
    }
    return pFirstSkill;
}

inline void AI_ResetTurn(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    STATLIST_SetUnitStat(pUnit, 0xD2, 0, 0);
}

// Adds a unit to the game's list of units that take turns; the first one in it goes first.
// 0x00000001403848D0
void sub_00000001403848D0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiParam_1403848D0* pParam)
{
    const int nUnitId = UNITS_GetUnitId(pUnit);
    if (UNITS_IsDead(pUnit))
        return;
    const short nSkillId = pParam->pMonStats->aSkills[1];
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkill(pUnit, nSkillId, false);
    if (pSkill)
        pSkill->pfnDone = sub_0000000140384830;
    if (Find(pGame->tUnitIds.begin(), pGame->tUnitIds.end(), nUnitId) == pGame->tUnitIds.end())
    {
        pGame->tUnitIds.push_back(nUnitId);
        UNITS_SetFlagEx(pUnit, 0x20000, 1);
        AI_ResetTurn(pGame, pUnit);
    }
    else if (pGame->tUnitIds.size() == 1)
        UNITS_SetFlagEx(pUnit, 0x20000, 0);
    else
        UNITS_SetFlagEx(pUnit, 0x20000, 1);
}

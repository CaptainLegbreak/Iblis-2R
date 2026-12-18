// 0x0000000140417D00  Source/D2Game/Player/PlrMsgCheats.cpp
// D2R-only (cheats): applies a list of stat overrides (a blz::list of value / stat id pairs, taken by value) to a
// unit, or reports that there is no unit; the list is destroyed on the way out (its clear at 0x140142230).

struct D2UnitStrc;

void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10
void sub_00000001400A7360(const char* szMessage);   // 0x00000001400A7360

struct StatOverride
{
    int nValue;                                      // +0x00
    int nStatId;                                     // +0x04
};

struct StatOverrideListNodeBase
{
    StatOverrideListNodeBase* pPrev;                 // +0x00
    StatOverrideListNodeBase* pNext;                 // +0x08
};

struct StatOverrideListNode : StatOverrideListNodeBase
{
    StatOverride tValue;                             // +0x10
};

struct StatOverrideList
{
    StatOverrideListNodeBase m_end;                  // +0x00
    unsigned long long m_size;                       // +0x10

    ~StatOverrideList()
    {
        clear();
    }

    void clear();   // 0x0000000140142230
};

// 0x0000000140417D00
void sub_0000000140417D00(D2UnitStrc* pUnit, StatOverrideList tOverrides)
{
    if (!pUnit)
    {
        sub_00000001400A7360("Can`t override stats: No Unit found");
        return;
    }

    for (StatOverrideListNodeBase* pNode = tOverrides.m_end.pNext; pNode != &tOverrides.m_end; pNode = pNode->pNext)
    {
        const StatOverride tOverride = static_cast<StatOverrideListNode*>(pNode)->tValue;
        STATLIST_SetUnitStat(pUnit, tOverride.nStatId, tOverride.nValue, 0);
    }
}

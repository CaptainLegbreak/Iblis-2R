// 0x0000000140192B40  Source/D2Client/Game/AutoGoldManager.cpp
// D2R-only (auto gold pickup): whether the unit is a gold item whose id is in the manager's list (blz::list<int>).

struct D2UnitStrc;

struct D2GoldListNodeBase
{
    D2GoldListNodeBase* pPrev;                       // +0x00
    D2GoldListNodeBase* pNext;                       // +0x08
};

struct D2GoldListNode : D2GoldListNodeBase
{
    int nUnitId;                                     // +0x10
};

struct D2GoldListIterator
{
    D2GoldListNodeBase* p;
};

struct D2GoldList
{
    D2GoldListNodeBase m_end;                        // +0x00
    unsigned long long m_size;                       // +0x10
};

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int ITEMS_GetPrimaryType(D2UnitStrc* pUnit); // 0x0000000140372C90
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330

// 0x0000000140192B40
bool sub_0000000140192B40(D2GoldList* pList, D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 4 || ITEMS_GetPrimaryType(pUnit) != 4)
    {
        return false;
    }

#line 151 "D2Client\\src\\Game\\AutoGoldManager.cpp"
    const int nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
    for (D2GoldListNodeBase* pNode = pList->m_end.pNext; pNode != &pList->m_end; pNode = pNode->pNext)
    {
        if (static_cast<D2GoldListNode*>(pNode)->nUnitId == nUnitId)
        {
            return true;
        }
    }
    return false;
}

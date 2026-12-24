struct D2UnitStrc { int dwUnitType; int dwClassId; unsigned int dwUnitId; };
struct D2StatListStrc;
D2StatListStrc* FOG_AllocPool(unsigned int nFlags, unsigned int nTimeout, int nType, unsigned int nId); // 0x000000014020D7D0
void sub_00000001401850D0(D2UnitStrc*, int, D2StatListStrc*); // 0x00000001401850D0
struct StatListCallback_140255AD0
{
    char unk0x00[0x80];
    void* pfnOnRemove;                      // 0x80
};
template<class List, class Callback>
inline void STATLIST_SetRemoveCallback(List* pList, Callback pfnRemove)
{
    reinterpret_cast<StatListCallback_140255AD0*>(pList)->pfnOnRemove = reinterpret_cast<void*>(pfnRemove);
}
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset); // 0x000000014020DFF0
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit) return 6;
    return pUnit->dwUnitType;
}
inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit) return -1;
    return pUnit->dwUnitId;
}
// 0x0000000140185220
void sub_0000000140185220(D2UnitStrc* pUnit)
{
    D2StatListStrc* pList = FOG_AllocPool(6, 50, UNITS_GetUnitType(pUnit), UNITS_GetUnitId(pUnit));
    if (pList)
    {
        STATLIST_SetRemoveCallback(pList, sub_00000001401850D0);
        Merge(pUnit, pList, 1);
    }
}

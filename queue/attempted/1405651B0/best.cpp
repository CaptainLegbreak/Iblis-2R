// iblis: std:c++17
template<class T> __forceinline T Hold1(T v) { T r = v; T& q = r; return q; }
template<class T> __forceinline T Hold2(const T& v) { T r = v; const T& q = r; return q; }
template<class T> struct HoldS { T v; };
template<class T> __forceinline T Hold3(T v) { HoldS<T> s; s.v = v; const HoldS<T>& r = s; return r.v; }
template<class T> __forceinline bool Hold4(T v) { bool b = !!v; bool& q = b; return q; }
template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Says how a unit is to be drawn see-through: 1 for a player or monster that has faded (stat 181) or a monster that carries
// an ethereal item, 5 for a player who has not and for an item. Returns whether there is anything to say.
struct StatList;
struct StatRecord;
struct ItemExtra_1405651B0
{
    char unk0x00[0x10];
    struct Unit* pNext;                     // 0x10
};
struct UnitData_1405651B0
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18, an item's; bit 22: ethereal
    char unk0x1C[0x38];
    unsigned char bHidden;                  // 0x54, an item's
    char unk0x55[0x4B];
    ItemExtra_1405651B0 tExtra;             // 0xA0, an item's
};
struct Unit
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x0C];
    UnitData_1405651B0* pData;              // 0x010
    char unk0x18[0x70];
    StatList* pStatList;                    // 0x088
    char unk0x90[0x12D];
    unsigned char nVersion;                 // 0x1BD
};
struct Inventory_1405651B0
{
    int dwSignature;                        // 0x00
    char unk0x04[0x0C];
    Unit* pFirstItem;                       // 0x10
};

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
void* GetPlayerData(Unit* pUnit);   // 0x000000014027D6D0

inline int GetStat(StatList* pList, unsigned char nVersion, int nStat)
{
    if (!pList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pList, nStat << 16, pRecord);
}
inline unsigned int GetItemFlag(Unit* pItem, unsigned int nFlag)
{ Unit* v_pItem = pItem;
    if (v_pItem && v_pItem->dwUnitType == 4 && v_pItem->pData)
        return v_pItem->pData->dwItemFlags & nFlag;
    return 0;
}
inline ItemExtra_1405651B0* GetItemExtra(Unit* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
        return &pItem->pData->tExtra;
    return nullptr;
}
inline Unit* GetNextItem(Unit* pItem)
{
    struct W_pExtra_1 { ItemExtra_1405651B0* v; }; W_pExtra_1 w_pExtra; w_pExtra.v = GetItemExtra(pItem);
    return w_pExtra.v ? w_pExtra.v->pNext : nullptr;
}
inline Unit* GetFirstItem(Inventory_1405651B0* pInventory)
{
    return pInventory && pInventory->dwSignature == 0x01020304 ? Hold1(pInventory->pFirstItem) : nullptr;
}

// 0x00000001405651B0
bool sub_00000001405651B0(void* pUnused, Unit* pUnit, int* pMode)
{ struct PW_pUnused { void* v; }; PW_pUnused l_pUnused; l_pUnused.v = pUnused;
    bool bResult = false;
    if (pUnit->dwUnitType == 0)
    {
        *pMode = !(GetStat(pUnit->pStatList, pUnit->nVersion, 181)) ? 5 : 1;
        bResult = true;
    }
    else if (pUnit->dwUnitType == 1)
    {
        if (pUnit->pData && (((unsigned char*)pUnit->pData)[0x1A] & 0x40))
        {
            bResult = true;
            *pMode = 1;
        }
        int& nFade = *(int*)&l_pUnused.v; nFade = GetStat(pUnit->pStatList, pUnit->nVersion, 181);
        if (nFade > 0)
        {
            if (nFade > 15)
            {
                *pMode = 1;
                return true;
            }
            for (Unit* pItem = GetFirstItem((Inventory_1405651B0*)GetPlayerData(pUnit)); pItem; pItem = GetNextItem(pItem))
            {
                if (pItem->dwUnitType != 4 || !pItem->pData)
                    break;
                if (pItem->pData->dwItemFlags & 0x400000)
                {
                    *pMode = 1;
                    return true;
                }
            }
        }
    }
    else if (pUnit->dwUnitType == 4)
    {
        if (!pUnit->pData || !pUnit->pData->bHidden)
        {
            *pMode = 5;
            return true;
        }
    }
    return bResult;
}

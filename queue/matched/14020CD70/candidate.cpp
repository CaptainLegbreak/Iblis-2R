extern "C" [[noreturn]] void __cdecl exit(int nCode);   // 0x00000001414E7F88
namespace Fog { const char* FOG_GetReturnAddress(); }   // 0x000000014074FF70
void FOG_DisplayHalt(int nCategory, const char* szMessage, const char* pReturnAddress, int nLine);   // 0x000000014074FB60
#define HALT() ((void)(FOG_DisplayHalt(6, "", Fog::FOG_GetReturnAddress(), 0), exit(-1), 0))

struct Entry_14020B870
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};
struct Table_14020B870
{
    Entry_14020B870* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};
Entry_14020B870* sub_000000014020B870(Table_14020B870* table, int key);   // 0x000000014020B870

struct Unit
{
    int nUnitType;                          // 0x00
    char aUnknown004[0x1BD - 4];
    unsigned char nVersion;                 // 0x1BD
};
int sub_000000014020E750(Unit* unit, int stat, unsigned short layer);   // 0x000000014020E750

struct StatOp
{
    unsigned short nOpStat;                 // 0x00
    unsigned short nStat;                   // 0x02
    unsigned char nOp;                      // 0x04
    unsigned char nParam;                   // 0x05
};
struct StatRecord
{
    char aUnknown00[0x4D];
    bool b4D;                               // 0x4D, other stats are worked out from this one
    bool b4E;                               // 0x4E
    bool b4F;                               // 0x4F
    unsigned char nOp;                      // 0x50
    char aUnknown51[3];
    unsigned short aOpStats[3];             // 0x54
    unsigned short aDependants[64];         // 0x5A
    StatOp aOps[16];                        // 0xDA
};
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0

struct StatList
{
    Unit* pUnit;                            // 0x00
    unsigned int dwOwnerType;               // 0x08
    char aUnknown00C[0x10];
    int flags;                              // 0x1C
    char aUnknown020[0x30 - 0x20];
    Table_14020B870 tPrimary;               // 0x30
    char aUnknown040[0xA0 - 0x40];
    Unit* pOwner;                           // 0xA0
    Table_14020B870 tSecondary;             // 0xA8
};

int sub_000000014020BFF0(void* pTarget, int nKey);   // 0x000000014020BFF0
struct D2StatListExStrc_14020BBF0;
struct D2ItemStatCostStrc_14020BBF0;
void sub_000000014020BBF0(D2StatListExStrc_14020BBF0* pList, int nStat, int nValue, D2ItemStatCostStrc_14020BBF0* pRecord, void* pUnit);   // 0x000000014020BBF0

inline void SetStat(StatList* pList, int nKey, int nValue, StatRecord* pRecord, void* pUnit)
{
    sub_000000014020BBF0((D2StatListExStrc_14020BBF0*)pList, nKey, nValue, (D2ItemStatCostStrc_14020BBF0*)pRecord, pUnit);
}
inline int GetType(const Unit* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->nUnitType;
}
inline int GetVersion(const Unit* pUnit)
{
    if (!pUnit)
        HALT();
    return pUnit->nVersion;
}

// Works out a stat of a list again, with the stats it is made from and the ones made from it.
// 0x000000014020CD70
int sub_000000014020CD70(StatList* pStatList, int nLayer_StatId, StatRecord* pRecord, void* pUnit)
{
    const int nValue = sub_000000014020BFF0(pStatList, nLayer_StatId);
    if (!pRecord->b4D)
    {
        SetStat(pStatList, nLayer_StatId, nValue, pRecord, pUnit);
        return nValue;
    }
    if (!nValue)
        SetStat(pStatList, nLayer_StatId, 0, pRecord, pUnit);
    const unsigned char nVersion = GetVersion(pStatList->pOwner);
    int bApply = 1;
    for (int i = 0; i < 3; ++i)
    {
        if (pRecord->aOpStats[i] == 0xFFFF)
            break;
        const int nStat = pRecord->aOpStats[i];
        StatRecord* pOther = sub_00000001400DD5D0(nVersion, nStat);
        const int nKey = pRecord->aOpStats[i] << 16;
        const int nOther = sub_000000014020CD70(pStatList, nKey, pOther, pUnit);
        SetStat(pStatList, nKey, nOther, pOther, pUnit);
        if (nOther)
        {
            switch (pRecord->nOp)
            {
            case 0:
            case 8:
            case 9:
            case 10:
            case 11:
                break;
            case 2:
            case 3:
                if (pStatList->dwOwnerType > 1) break;
                if (pRecord->aOps[i].nOpStat == 0xFFFF) break;
                {
                    Entry_14020B870* pEntry = sub_000000014020B870(pStatList->flags < 0 ? &pStatList->tSecondary : &pStatList->tPrimary, pRecord->aOps[i].nOpStat << 16);
                    if (pEntry && pEntry->nValue > 0)
                        bApply = 0;
                }
                break;
            case 4:
            case 5:
                if (pStatList->pUnit && (GetType(pStatList->pUnit) == 0 || GetType(pStatList->pUnit) == 1))
                {
                    if (pRecord->aOps[i].nOpStat == 0xFFFF) break;
                    if (sub_000000014020E750(pStatList->pUnit, pRecord->aOps[i].nOpStat, 0) <= 0)
                        break;
                    bApply = 0;
                }
                break;
            case 6:
            case 7:
                if (pStatList->dwOwnerType > 1)
                    break;
                bApply = 0;
                break;
            case 13:
                if (pStatList->dwOwnerType == 4)
                    bApply = 0;
                break;
            default:
                bApply = 0;
                break;
            }
        }
    }
    if (bApply && nValue)
    {
        SetStat(pStatList, nLayer_StatId, nValue, pRecord, pUnit);
        for (int i = 0; i < 64; ++i)
        {
            if (pRecord->aDependants[i] == 0xFFFF)
                break;
            const int nStat = pRecord->aDependants[i];
            StatRecord* pOther = sub_00000001400DD5D0(nVersion, nStat);
            const int nKey = pRecord->aDependants[i] << 16;
            const int nOther = sub_000000014020CD70(pStatList, nKey, pOther, pUnit);
            SetStat(pStatList, nKey, nOther, pOther, pUnit);
        }
    }
    return nValue;
}

// Gives a unit a new stat list built from a list of stat changes: changes of kind 0 (base layer) and kind 1 (with their
// own layer) are set on the list and reported; returns whether any was applied.
struct StatList;

struct Unit
{
    int type;                   // 0x00
    unsigned int classId;       // 0x04
    unsigned int id;            // 0x08
    char pad0C[0x1BD - 0x0C];
    unsigned char tableIndex;   // 0x1BD
};

struct StatChange_1403CE4B0
{
    int nValue;                 // 0x00
    char pad04[4];
    unsigned short nLayer;      // 0x08
    char pad0A[6];
    unsigned long long nKind;   // 0x10
    int nStat;                  // 0x18
    char pad1C[4];
};

struct StatChanges_1403CE4B0
{
    StatChange_1403CE4B0* pData;    // 0x00
    unsigned long long nCount;      // 0x08
};

struct D2StatListStrc;
D2StatListStrc* AllocState(unsigned, unsigned, int, unsigned);   // 0x0000000140253420
struct D2UnitStrc;
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
int STATLIST_SetStatValue(unsigned char, StatList*, int, int, unsigned short);   // 0x0000000140254220
void sub_000000014033BC50(Unit*, int, int, Unit*, unsigned short);   // 0x000000014033BC50
// iblis: differs its definition takes the stat as unsigned short, but this caller passes the full int with no zero-extension

// 0x00000001403CE4B0
int sub_00000001403CE4B0(Unit* pUnit, const StatChanges_1403CE4B0* pChanges)
{
    StatList* pList = (StatList*)AllocState(0, 0, !pUnit ? 6 : pUnit->type, !pUnit ? -1 : pUnit->id);
    if (!pList)
        return 0;

    Merge((D2UnitStrc*)pUnit, (D2StatListStrc*)pList, 1);
    unsigned char nVersion = !pUnit ? 0 : pUnit->tableIndex;
    int bApplied = 0;
    const StatChange_1403CE4B0* pEnd = pChanges->pData + pChanges->nCount;
    for (const StatChange_1403CE4B0* p = pChanges->pData; p != pEnd; ++p)
    {
        if (p->nKind == 1)
        {
            int nStat = p->nStat;
            int nValue = p->nValue;
            unsigned short nLayer = p->nLayer;
            STATLIST_SetStatValue(nVersion, pList, nStat, nValue, nLayer);
            sub_000000014033BC50(pUnit, nStat, nValue, pUnit, nLayer);
            bApplied = 1;
        }
        else if (p->nKind == 0)
        {
            int nStat = p->nStat;
            int nValue = p->nValue;
            STATLIST_SetStatValue(nVersion, pList, nStat, nValue, 0);
            sub_000000014033BC50(pUnit, nStat, nValue, pUnit, 0);
            bApplied = 1;
        }
    }
    return bApplied;
}

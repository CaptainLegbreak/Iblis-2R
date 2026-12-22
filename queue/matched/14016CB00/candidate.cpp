// Adds up stat 15 of the listed players that are still linked in the player their inventory names.
struct StatList;
struct StatRecord;
struct Record_1400F94C0;

struct Unit
{
    int nUnitType;                      // 0x000
    int nClassId;                       // 0x004
    int id;                             // 0x008
    char pad00C[0x7C];
    StatList* stats;                    // 0x088
    char pad090[0x12D];
    unsigned char tableIndex;           // 0x1BD
};

struct Member_14016CB00
{
    int nUnitId;                        // 0x00
    char pad04[0x0C];
    Member_14016CB00* pNext;            // 0x10
};

struct Inventory_14016CB00
{
    unsigned int nSignature;            // 0x00
    char pad04[0x44];
    int nLeaderId;                      // 0x48
    char pad4C[0x1C];
    Member_14016CB00* pMembers;         // 0x68
};

struct Array_14016CB00
{
    int** pData;                        // 0x00
    unsigned long long nSize;           // 0x08
};

Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void* GetPlayerData(Unit* pUnit);   // 0x000000014027D6D0
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nStat, StatRecord* pRecord);   // 0x0000000140250F10

static __forceinline int GetLeaderId(Inventory_14016CB00* pInventory)
{
    int nLeaderId = -1;
    if (pInventory && pInventory->nSignature == 0x01020304)
        nLeaderId = pInventory->nLeaderId;
    return nLeaderId;
}

static __forceinline bool IsMember(Unit* pLeader, const int& nUnitId)
{
    Inventory_14016CB00* pInventory = static_cast<Inventory_14016CB00*>(GetPlayerData(pLeader));
    int nId = nUnitId;
    for (Member_14016CB00* pMember = pInventory->pMembers; pMember; pMember = pMember->pNext)
        if (pMember->nUnitId == nId)
            return true;
    return false;
}

static __forceinline int GetStat(Unit* pUnit, int nStat)
{
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStatList, nStat << 16, reinterpret_cast<StatRecord*>(pRecord));
}

// 0x000000014016CB00
int sub_000000014016CB00(Array_14016CB00* pArray)
{
    int nTotal = 0;
    int** pEnd = pArray->pData + pArray->nSize;
    for (int** pp = pArray->pData; pp != pEnd; ++pp)
    {
        Unit* pUnit = sub_000000014006DD30(**pp, 0);
        if (!pUnit)
            continue;
        int nLeaderId = GetLeaderId(static_cast<Inventory_14016CB00*>(GetPlayerData(pUnit)));
        if (IsMember(sub_000000014006DD30(nLeaderId, 0), pUnit->id))
            nTotal += GetStat(pUnit, 15);
    }
    return nTotal;
}

// Adds up stat 15 of the listed players that are still linked in the player their inventory names.
struct StatList;
struct StatRecord;
struct Record_1400DD5D0;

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

struct Member_14013E9E0
{
    int nUnitId;                        // 0x00
    char pad04[0x0C];
    Member_14013E9E0* pNext;            // 0x10
};

struct Inventory_14013E9E0
{
    unsigned int nSignature;            // 0x00
    char pad04[0x44];
    int nLeaderId;                      // 0x48
    char pad4C[0x1C];
    Member_14013E9E0* pMembers;         // 0x68
};

struct Array_14013E9E0
{
    int** pData;                        // 0x00
    unsigned long long nSize;           // 0x08
};

// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
void* GetPlayerData(Unit* pUnit);   // 0x0000000140236970
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int GetTotal(StatList* pStatList, int nStat, StatRecord* pRecord);   // 0x000000014020BB70

static __forceinline int GetLeaderId(Inventory_14013E9E0* pInventory)
{
    int nLeaderId = -1;
    if (pInventory && pInventory->nSignature == 0x01020304)
        nLeaderId = pInventory->nLeaderId;
    return nLeaderId;
}

static __forceinline bool IsMember(Unit* pLeader, const int& nUnitId)
{
    Inventory_14013E9E0* pInventory = static_cast<Inventory_14013E9E0*>(GetPlayerData(pLeader));
    int nId = nUnitId;
    for (Member_14013E9E0* pMember = pInventory->pMembers; pMember; pMember = pMember->pNext)
        if (pMember->nUnitId == nId)
            return true;
    return false;
}

static __forceinline int GetStat(Unit* pUnit, int nStat)
{
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStatList, nStat << 16, reinterpret_cast<StatRecord*>(pRecord));
}

// 0x000000014013E9E0
int sub_000000014013E9E0(Array_14013E9E0* pArray)
{
    int nTotal = 0;
    int** pEnd = pArray->pData + pArray->nSize;
    for (int** pp = pArray->pData; pp != pEnd; ++pp)
    {
        Unit* pUnit = CLIENT_FindUnit(**pp, 0);
        if (!pUnit)
            continue;
        int nLeaderId = GetLeaderId(static_cast<Inventory_14013E9E0*>(GetPlayerData(pUnit)));
        if (IsMember(CLIENT_FindUnit(nLeaderId, 0), pUnit->id))
            nTotal += GetStat(pUnit, 15);
    }
    return nTotal;
}

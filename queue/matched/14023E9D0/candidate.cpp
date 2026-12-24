// Returns whether any active player entry in the list has a flagged member somewhere along its chain of linked
// records.
struct Unit;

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
void* GetPlayerData(Unit*);   // 0x0000000140236970

struct Link_14023E9D0;

struct Chain_14023E9D0
{
    char unk0x00[0x10];
    Link_14023E9D0* pNext;              // 0x10
};

struct Record_14023E9D0
{
    char unk0x00[0x9C];
    unsigned char bFlagged;             // 0x9C
    char unk0x9D[0x03];
    Chain_14023E9D0 tChain;             // 0xA0
};

struct Link_14023E9D0
{
    int nType;                          // 0x00
    char unk0x04[0x0C];
    Record_14023E9D0* pRecord;          // 0x10
};

struct PlayerData_14023E9D0
{
    int nMagic;                         // 0x00
    char unk0x04[0x0C];
    Link_14023E9D0* pFirst;             // 0x10
};

struct Entry_14023E9D0
{
    int nUnitId;                        // 0x00
    char unk0x04[0x04];
    unsigned char bActive;              // 0x08
    char unk0x09;
    unsigned char nState;               // 0x0A
    char unk0x0B[0x05];
    Entry_14023E9D0* pNext;             // 0x10
};

struct Owner_14023E9D0
{
    char unk0x00[0x68];
    Entry_14023E9D0* pFirst;            // 0x68
};

// 0x000000014023E9D0
int sub_000000014023E9D0(Owner_14023E9D0* pOwner)
{
    for (Entry_14023E9D0* pEntry = pOwner->pFirst; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nState != 1 || !pEntry->bActive || !pEntry->nUnitId)
            continue;
        Unit* pUnit = CLIENT_FindUnit(pEntry->nUnitId, 0);
        if (!pUnit)
            continue;
        PlayerData_14023E9D0* pData = (PlayerData_14023E9D0*)GetPlayerData(pUnit);
        if (!pData || pData->nMagic != 0x1020304)
            continue;
        for (Link_14023E9D0* pLink = pData->pFirst; pLink; )
        {
            if (pLink->pRecord->bFlagged > 0)
                return 1;
            if (pLink->nType != 4)
                break;
            Record_14023E9D0* pRecord = pLink->pRecord;
            if (!pRecord)
                break;
            Chain_14023E9D0* pChain = &pRecord->tChain;
            if (!pChain)
                break;
            pLink = pChain->pNext;
        }
    }
    return 0;
}

// Returns whether any active player entry in the list has a flagged member somewhere along its chain of linked
// records.
struct Unit;

Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void* GetPlayerData(Unit*);   // 0x000000014027D6D0

struct Link_1402859A0;

struct Chain_1402859A0
{
    char unk0x00[0x10];
    Link_1402859A0* pNext;              // 0x10
};

struct Record_1402859A0
{
    char unk0x00[0x9C];
    unsigned char bFlagged;             // 0x9C
    char unk0x9D[0x03];
    Chain_1402859A0 tChain;             // 0xA0
};

struct Link_1402859A0
{
    int nType;                          // 0x00
    char unk0x04[0x0C];
    Record_1402859A0* pRecord;          // 0x10
};

struct PlayerData_1402859A0
{
    int nMagic;                         // 0x00
    char unk0x04[0x0C];
    Link_1402859A0* pFirst;             // 0x10
};

struct Entry_1402859A0
{
    int nUnitId;                        // 0x00
    char unk0x04[0x04];
    unsigned char bActive;              // 0x08
    char unk0x09;
    unsigned char nState;               // 0x0A
    char unk0x0B[0x05];
    Entry_1402859A0* pNext;             // 0x10
};

struct Owner_1402859A0
{
    char unk0x00[0x68];
    Entry_1402859A0* pFirst;            // 0x68
};

// 0x00000001402859A0
int sub_00000001402859A0(Owner_1402859A0* pOwner)
{
    for (Entry_1402859A0* pEntry = pOwner->pFirst; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nState != 1 || !pEntry->bActive || !pEntry->nUnitId)
            continue;
        Unit* pUnit = sub_000000014006DD30(pEntry->nUnitId, 0);
        if (!pUnit)
            continue;
        PlayerData_1402859A0* pData = (PlayerData_1402859A0*)GetPlayerData(pUnit);
        if (!pData || pData->nMagic != 0x1020304)
            continue;
        for (Link_1402859A0* pLink = pData->pFirst; pLink; )
        {
            if (pLink->pRecord->bFlagged > 0)
                return 1;
            if (pLink->nType != 4)
                break;
            Record_1402859A0* pRecord = pLink->pRecord;
            if (!pRecord)
                break;
            Chain_1402859A0* pChain = &pRecord->tChain;
            if (!pChain)
                break;
            pLink = pChain->pNext;
        }
    }
    return 0;
}

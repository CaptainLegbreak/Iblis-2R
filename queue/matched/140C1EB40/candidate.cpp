struct ItemData_140C1EB40
{
    char unk0x00[0x54];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nInvPage;                 // 0x55
    char unk0x56[0x4A];
    struct Extra
    {
        char unk0x00[0x19];
        signed char nNodePosition;          // 0x19
    } tExtra;                               // 0xA0
};
struct Unit
{
    int type;                               // 0x00
    int classId;                            // 0x04
    unsigned int id;                        // 0x08
    ItemData_140C1EB40* pItemData;          // 0x10
};

struct sub_0000000140C6D100_Link
{
    unsigned char pad0[4];
    int nType;                              // 0x04
    unsigned int dwUnitId;                  // 0x08
    unsigned int dwOwnerId;                 // 0x0C
    unsigned char pad10[0x10];
    int nState;                             // 0x20
    unsigned char pad24[0xC];
    sub_0000000140C6D100_Link* pNext;                  // 0x30
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
Unit* sub_000000014006B290(int);   // 0x000000014006B290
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

// Where an item is, as the message tells it.
struct Message_140C1EB40
{
    char unk0x00[0x10];
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x1C];
    int nPlace;                             // 0x30
    unsigned int nBodyLoc;                  // 0x34

    void set_place(int nValue) { nHasBits |= 0x8; nPlace = nValue; }
    void set_body_loc(unsigned int nValue) { nHasBits |= 0x10; nBodyLoc = nValue; }
    void set_has() { nHasBits |= 0x10; }
};

inline unsigned char GetInvPage(const Unit* pItem) { return pItem->type == 4 && pItem->pItemData ? pItem->pItemData->nInvPage : 0xFF; }
inline unsigned char GetBodyLoc(const Unit* pItem) { if (pItem->type != 4) return 0; ItemData_140C1EB40* p = pItem->pItemData; return p ? p->nBodyLoc : 0; }
inline ItemData_140C1EB40::Extra* GetExtra(const Unit* pItem) { return pItem->type == 4 && pItem->pItemData ? &pItem->pItemData->tExtra : nullptr; }

// The player's hired companion.
inline Unit* GetHireling()
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return nullptr;
    sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0;
    unsigned int dwOwnerId = pPlayer->id;
    for (; pLink; pLink = pLink->pNext)
    {
        if (pLink->nType == 7 && pLink->dwOwnerId == dwOwnerId && pLink->nState == 0)
            break;
    }
    if (!pLink || pLink->dwUnitId == 0xFFFFFFFF)
        return nullptr;
    return CLIENT_FindUnit(pLink->dwUnitId, 1);
}

// Writes down where an item is: on the player, on the hired companion, in the stash or the cube, and on which body part.
// 0x0000000140C1EB40
void sub_0000000140C1EB40(Message_140C1EB40* pMessage, const Unit* pOwner, const Unit* pItem)
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pItem || !pPlayer || !pMessage || !pOwner)
        return;

    const unsigned char nPage = GetInvPage(pItem);
    Unit* pHireling = GetHireling();
    if (pHireling && pHireling == pOwner)
        pMessage->set_place(4);
    else if (nPage == 4)
        pMessage->set_place(5);
    else if (nPage == 1 || nPage == 2)
        pMessage->set_place(8);
    else if (nPage == 3)
        pMessage->set_place(7);

    if (const ItemData_140C1EB40::Extra* pExtra = GetExtra(pItem))
    {
        switch (pExtra->nNodePosition)
        {
        case 1:
            pMessage->set_place(1);
            break;
        case 2:
            pMessage->set_place(2);
            break;
        case 3:
            pMessage->set_place(3);
            break;
        }
    }
    pMessage->set_body_loc(GetBodyLoc(pItem));
}

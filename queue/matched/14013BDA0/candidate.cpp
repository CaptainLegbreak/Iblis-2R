struct D2UnitStrc
{
    unsigned char pad0[8];
    unsigned int id;
};
struct sub_0000000140C6D100_Link
{
    unsigned char pad0[4];
    int nType;
    unsigned int dwUnitId;
    unsigned int dwOwnerId;
    unsigned char pad10[0x10];
    int nState;
    unsigned char pad24[0xC];
    sub_0000000140C6D100_Link* pNext;
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
D2UnitStrc* sub_000000014006B290(int);   // 0x000000014006B290
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
D2UnitStrc* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline D2UnitStrc* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
int ITEMSIsA(void*,int); // 0x000000014022CD00

// The local player's hired companion (the inlined 0x140C6D100).
inline D2UnitStrc* GetCompanion_14013BDA0()
{
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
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

// Whether the object is of type 0x4D, 0x51 or 0x52; when the flag at 0x141DCF25F is set, only while the player also
// has a companion.
// 0x000000014013BDA0
bool sub_000000014013BDA0(void* pObject)
{
    bool bMatch = ITEMSIsA(pObject, 0x4D) || ITEMSIsA(pObject, 0x51)
        || ITEMSIsA(pObject, 0x52);
    if (g_0000000141DCF25F && !GetCompanion_14013BDA0())
        return false;
    return bMatch;
}

#pragma pack(push, 1)
struct Packet_1400E69A0
{
    unsigned char nId;                      // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
    unsigned char nValue;                    // 0x06
};
#pragma pack(pop)
struct Unit
{
    int dwUnitType;                         // 0x000
    char pad004[0x124 - 0x04];
    unsigned int flags;                     // 0x124
};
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
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0
struct Node_00000001400E7DA0
{
    int nId;                                // 0x00
    Node_00000001400E7DA0* pNext;           // 0x08
};
struct Unit_00000001400E7DA0
{
    char unk0x000[0x48];
    int nId;                                // 0x048
    int nValue;                              // 0x04C
    char unk0x050[0x28];
    Node_00000001400E7DA0* pNodes;          // 0x078
    char unk0x080[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;           // 0x148
};
extern Unit_00000001400E7DA0* g_0000000141DE5628;   // 0x0000000141DE5628
inline Unit_00000001400E7DA0* FindPlayer(int nId)
{
    Unit_00000001400E7DA0* pUnit = g_0000000141DE5628;
    if (nId != -1)
    {
        for (; pUnit; pUnit = pUnit->pNext)
        {
            if (pUnit->nId == nId)
                return pUnit;
            for (Node_00000001400E7DA0* pNode = pUnit->pNodes; pNode; pNode = pNode->pNext)
            {
                if (pNode->nId == nId)
                    return pUnit;
            }
        }
    }
    return nullptr;
}
inline void SetPlayerLife_1400E69A0(int nId, unsigned char nValue)
{
    Unit_00000001400E7DA0* pPlayer = FindPlayer(nId);
    if (pPlayer)
        pPlayer->nValue = nValue;
}

// How much life another unit has left: a monster's stat, or the percentage kept for a player.
// 0x00000001400E69A0
void sub_00000001400E69A0(const Packet_1400E69A0* pPacket)
{
    Unit* pUnit = CLIENT_FindUnit(pPacket->nUnitId, pPacket->nUnitType);
    if (!pUnit || pUnit == sub_000000014006B290(g_PlayerIndex) || (pUnit->flags & 0x200))
        return;
    if (pUnit->dwUnitType == 1)
        STATLIST_SetUnitStat(pUnit, 6, pPacket->nValue << 8, 0);
    else
        SetPlayerLife_1400E69A0(pPacket->nUnitId, static_cast<unsigned char>(pPacket->nValue * 100 / 128));
}

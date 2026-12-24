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
void sub_000000014010FA00(Unit* pUnit, Unit* pTarget);   // 0x000000014010FA00

#pragma pack(push, 1)
struct Unk1400E3D70Packet
{
    unsigned char nHeader;                  // 0x00
    unsigned int dwUnitId;                  // 0x01
    unsigned int dwTargetId;                // 0x05
    unsigned char nTargetType;              // 0x09
};
#pragma pack(pop)

// 0x00000001400E3D70
void sub_00000001400E3D70(const Unk1400E3D70Packet* pPacket)
{
    unsigned int dwTargetId = pPacket->dwTargetId;
    unsigned char nTargetType = pPacket->nTargetType;
    Unit* pUnit = CLIENT_FindUnit(pPacket->dwUnitId, 3);
    if (!pUnit)
        return;

    Unit* pTarget = CLIENT_FindUnit(dwTargetId, nTargetType);
    if (pTarget)
        sub_000000014010FA00(pUnit, pTarget);
}

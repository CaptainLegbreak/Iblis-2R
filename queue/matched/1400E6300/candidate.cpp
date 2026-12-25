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
#pragma pack(push, 1)
struct Packet_1400E6300
{
    unsigned char nId;                      // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned short nSkillId;                // 0x02
    int nUnitId;                            // 0x04
};
#pragma pack(pop)
void sub_000000014018C4C0(Unit* pUnit, int nId);   // 0x000000014018C4C0
void sub_000000014018CB40(Unit* pUnit, int nId);   // 0x000000014018CB40

// Runs both steps for the id the message gives on the unit it names.
// 0x00000001400E6300
void sub_00000001400E6300(const Packet_1400E6300* pPacket)
{
    Unit* pUnit = CLIENT_FindUnit(pPacket->nUnitId, pPacket->nUnitType);
    if (pUnit)
    {
        int nSkillId = pPacket->nSkillId;
        sub_000000014018C4C0(pUnit, nSkillId);
        sub_000000014018CB40(pUnit, nSkillId);
    }
}

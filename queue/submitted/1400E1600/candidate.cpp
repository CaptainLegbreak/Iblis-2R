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

struct sub_000000014006DF60_Object;
void sub_00000001400B2F80(sub_000000014006DF60_Object* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400B2F80
void MISSILE_DoSkillWithTempTarget(Unit* pUnit, int nFirst, int nSecond, Unit* pTarget, int nThird, int nFourth, unsigned short nFifth);   // 0x000000014018CEC0

// The unit's type, at its start.
struct UnitType_1400E1600
{
    unsigned int nType;                 // 0x00
};

#pragma pack(push, 1)
// A packet naming two units and the values to apply between them.
struct Packet_1400E1600
{
    unsigned char nCommand;             // 0x00
    unsigned char nUnitType;            // 0x01
    int nUnitId;                        // 0x02
    unsigned short n06;                 // 0x06
    unsigned char n08;                  // 0x08
    unsigned char nTargetType;          // 0x09
    int nTargetId;                      // 0x0A
    unsigned short n0E;                 // 0x0E
    unsigned short n10;                 // 0x10
    unsigned short n12;                 // 0x12
};
#pragma pack(pop)

// 0x00000001400E1600
void sub_00000001400E1600(const Packet_1400E1600* pPacket)
{
    Unit* pUnit = CLIENT_FindUnit(pPacket->nUnitId, pPacket->nUnitType);
    if (!pUnit)
        return;
    if (reinterpret_cast<UnitType_1400E1600*>(pUnit)->nType <= 1)
        sub_00000001400B2F80(reinterpret_cast<sub_000000014006DF60_Object*>(pUnit), pPacket->n0E, pPacket->n10, 0, 0, 0);
    Unit* pTarget = CLIENT_FindUnit(pPacket->nTargetId, pPacket->nTargetType);
    if (pTarget)
        MISSILE_DoSkillWithTempTarget(pUnit, pPacket->n06, pPacket->n08, pTarget, 0, 0, pPacket->n12);
}

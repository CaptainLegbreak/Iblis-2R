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
void sub_0000000140185280(Unit* pUnit, int nOffset, int nValue, unsigned char nFlag);   // 0x0000000140185280

#pragma pack(push, 1)
struct Packet_1400E12A0
{
    unsigned char nCmd;
    int nUnitId;           // 0x01
    unsigned char nRaw;    // 0x05
    unsigned char nValue;  // 0x06
    unsigned char nFlag;   // 0x07
};
#pragma pack(pop)

// 0x00000001400E12A0
void sub_00000001400E12A0(const Packet_1400E12A0* pPacket)
{
    int nRaw = pPacket->nRaw;
    int nValue = pPacket->nValue;
    unsigned char nFlag = pPacket->nFlag;
    Unit* pUnit = CLIENT_FindUnit(pPacket->nUnitId, 0);
    if (pUnit)
    {
        int nOffset = nRaw > 0x80 ? nRaw - 0x100 : nRaw;
        sub_0000000140185280(pUnit, nOffset, nValue, nFlag);
    }
}

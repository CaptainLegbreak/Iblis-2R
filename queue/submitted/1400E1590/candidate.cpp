struct Unit_1400E1590;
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

struct Data_1400E1590
{
    char aUnk00[0x58];
    int nValue;   // 0x58
};
struct UnitView_1400E1590
{
    int nType;               // 0x00
    char aUnk04[0xC];
    Data_1400E1590* pData;   // 0x10
};

#pragma pack(push, 1)
struct Packet_1400E1590
{
    unsigned char nCmd;
    int nUnitId;              // 0x01
    unsigned short nValue;    // 0x05
};
#pragma pack(pop)

// 0x00000001400E1590
void sub_00000001400E1590(const Packet_1400E1590* pPacket)
{
    Packet_1400E1590 packet = *pPacket;
    UnitView_1400E1590* pUnit = reinterpret_cast<UnitView_1400E1590*>(CLIENT_FindUnit(packet.nUnitId, 1));
    if (pUnit)
    {
        int nValue = packet.nValue == 0xFFFF ? -1 : packet.nValue;
        if (pUnit->nType == 1 && pUnit->pData)
            pUnit->pData->nValue = nValue;
    }
}

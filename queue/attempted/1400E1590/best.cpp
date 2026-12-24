struct Unit_1400E1590;
struct Unit;
Unit* sub_0000000140067470(int, int);   // 0x0000000140067470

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
    UnitView_1400E1590* pUnit = reinterpret_cast<UnitView_1400E1590*>(sub_0000000140067470(packet.nUnitId, 1));
    if (pUnit)
    {
        int nValue = packet.nValue == 0xFFFF ? -1 : packet.nValue;
        if (pUnit->nType == 1 && pUnit->pData)
            pUnit->pData->nValue = nValue;
    }
}

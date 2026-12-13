struct Unit_1400FD790;
struct Unit;
Unit* sub_000000014006DD30(int, int);   // 0x000000014006DD30

struct Data_1400FD790
{
    char aUnk00[0x58];
    int nValue;   // 0x58
};
struct UnitView_1400FD790
{
    int nType;               // 0x00
    char aUnk04[0xC];
    Data_1400FD790* pData;   // 0x10
};

#pragma pack(push, 1)
struct Packet_1400FD790
{
    unsigned char nCmd;
    int nUnitId;              // 0x01
    unsigned short nValue;    // 0x05
};
#pragma pack(pop)

// 0x00000001400FD790
void sub_00000001400FD790(const Packet_1400FD790* pPacket)
{
    Packet_1400FD790 packet = *pPacket;
    UnitView_1400FD790* pUnit = reinterpret_cast<UnitView_1400FD790*>(sub_000000014006DD30(packet.nUnitId, 1));
    if (pUnit)
    {
        int nValue = packet.nValue == 0xFFFF ? -1 : packet.nValue;
        if (pUnit->nType == 1 && pUnit->pData)
            pUnit->pData->nValue = nValue;
    }
}

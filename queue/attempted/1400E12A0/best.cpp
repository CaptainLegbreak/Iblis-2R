struct Unit;
Unit* sub_0000000140067470(int, int);   // 0x0000000140067470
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
    Unit* pUnit = sub_0000000140067470(pPacket->nUnitId, 0);
    if (pUnit)
    {
        int nOffset = nRaw > 0x80 ? nRaw - 0x100 : nRaw;
        sub_0000000140185280(pUnit, nOffset, nValue, nFlag);
    }
}

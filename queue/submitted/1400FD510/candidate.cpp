struct Unit;
Unit* sub_000000014006DD30(int, int);   // 0x000000014006DD30
void sub_00000001401BC6D0(Unit* pUnit, int nOffset, int nValue, unsigned char nFlag);   // 0x00000001401BC6D0

#pragma pack(push, 1)
struct Packet_1400FD510
{
    unsigned char nCmd;
    int nUnitId;           // 0x01
    unsigned char nRaw;    // 0x05
    unsigned char nValue;  // 0x06
    unsigned char nFlag;   // 0x07
};
#pragma pack(pop)

// 0x00000001400FD510
void sub_00000001400FD510(const Packet_1400FD510* pPacket)
{
    int nRaw = pPacket->nRaw;
    int nValue = pPacket->nValue;
    unsigned char nFlag = pPacket->nFlag;
    Unit* pUnit = sub_000000014006DD30(pPacket->nUnitId, 0);
    if (pUnit)
    {
        int nOffset = nRaw > 0x80 ? nRaw - 0x100 : nRaw;
        sub_00000001401BC6D0(pUnit, nOffset, nValue, nFlag);
    }
}

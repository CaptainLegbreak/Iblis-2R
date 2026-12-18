// Builds a 7-byte client packet {u8, u16, u16, u16} and sends it through the call D2RLoader redirected to D2RCore.
// Written from the disassembly.

#pragma pack(push, 1)
struct sub_00000001400EC670_Packet
{
    unsigned char nHeader;                           // +0x00
    unsigned short nFirst;                           // +0x01
    unsigned short nSecond;                          // +0x03
    unsigned short nThird;                           // +0x05
};
#pragma pack(pop)

void sub_0000000143E2B73C_Unknown(sub_00000001400EC670_Packet* pPacket, int nSize);

// 0x00000001400EC670
void sub_00000001400EC670(unsigned char nHeader, unsigned short nFirst, unsigned short nSecond, unsigned short nThird)
{
    sub_00000001400EC670_Packet tPacket;
    tPacket.nHeader = nHeader;
    tPacket.nFirst = nFirst;
    tPacket.nSecond = nSecond;
    tPacket.nThird = nThird;
    sub_0000000143E2B73C_Unknown(&tPacket, sizeof(tPacket));
}

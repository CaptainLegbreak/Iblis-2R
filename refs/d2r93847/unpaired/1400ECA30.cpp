// Sends packet 0x4F {u8 id (bit 7 = flag), int value} (6 bytes) through the D2RCore-redirected sender. Written from
// the disassembly.

#pragma pack(push, 1)
struct sub_00000001400ECA30_Packet
{
    unsigned char nHeader;                           // +0x00
    unsigned char nId;                               // +0x01
    int nValue;                                      // +0x02
};
#pragma pack(pop)

// D2RLoader redirected this call to D2RCore (0x143E2B73C); the original callee is unknown, so it has no marker.
void sub_0000000143E2B73C_Unknown(sub_00000001400ECA30_Packet* pPacket, int nSize);

// 0x00000001400ECA30
void sub_00000001400ECA30(unsigned char nId, int nValue, int bFlag)
{
    sub_00000001400ECA30_Packet tPacket;
    tPacket.nHeader = 0x4F;
    tPacket.nId = nId;
    tPacket.nValue = nValue;
    if (bFlag)
        tPacket.nId = nId | 0x80;
    sub_0000000143E2B73C_Unknown(&tPacket, 6);
}

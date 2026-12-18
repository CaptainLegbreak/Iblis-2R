#pragma pack(push, 1)
struct sub_00000001400ECA00_Packet
{
    unsigned char nHeader;                           // +0x00
    unsigned char nType;                             // +0x01
    int nValue;                                      // +0x02
};
#pragma pack(pop)

void sub_0000000143E2B73C_Unknown(sub_00000001400ECA00_Packet* pPacket, int nSize);

// 0x00000001400ECA00
void sub_00000001400ECA00(unsigned char nType, int nValue)
{
    sub_00000001400ECA00_Packet tPacket;
    tPacket.nType = nType;
    tPacket.nValue = nValue;
    tPacket.nHeader = 0x4F;
    sub_0000000143E2B73C_Unknown(&tPacket, 6);
}

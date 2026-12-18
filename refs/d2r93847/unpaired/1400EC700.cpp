#pragma pack(push, 1)
struct sub_00000001400EC700_Packet
{
    unsigned char nHeader;                           // +0x00
    unsigned short nFirst;                           // +0x01
    unsigned short nSecond;                          // +0x03
};
#pragma pack(pop)

void sub_0000000143E2B73C_Unknown(sub_00000001400EC700_Packet* pPacket, int nSize);

// 0x00000001400EC700
void sub_00000001400EC700(unsigned char nHeader, unsigned short nFirst, unsigned short nSecond)
{
    sub_00000001400EC700_Packet tPacket;
    tPacket.nHeader = nHeader;
    tPacket.nFirst = nFirst;
    tPacket.nSecond = nSecond;
    sub_0000000143E2B73C_Unknown(&tPacket, 5);
}

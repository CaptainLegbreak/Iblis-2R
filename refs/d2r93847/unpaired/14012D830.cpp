#pragma pack(push, 1)
struct sub_000000014012D830_Packet
{
    unsigned char nHeader;                           // +0x00
    int nUnitId;                                     // +0x01
    unsigned short nValue5;                          // +0x05
    unsigned short nValue7;                          // +0x07
    unsigned short nValue9;                          // +0x09
    unsigned short nValueB;                          // +0x0B
};
#pragma pack(pop)

void sub_0000000140138270(int nUnitId, int nValue5, int nValue7, int nValue9, int nValueB);   // 0x0000000140138270

// 0x000000014012D830
void sub_000000014012D830(sub_000000014012D830_Packet* pPacket)
{
    sub_0000000140138270(pPacket->nUnitId, pPacket->nValue5, pPacket->nValue7, pPacket->nValue9, pPacket->nValueB);
}

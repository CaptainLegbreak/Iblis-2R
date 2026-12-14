#pragma pack(push, 1)
struct Packet_14014AE80
{
    unsigned char nCommand;             // 0x00
    unsigned char nType;                // 0x01
    unsigned short nValue;              // 0x02
    int nId;                            // 0x04
};
#pragma pack(pop)

void sub_0000000140146840(const void* pData, int nSize);   // 0x0000000140146840

// Sends command 0x31.
// 0x000000014014AE80
void sub_000000014014AE80(int nId, unsigned char nType, unsigned short nValue)
{
    Packet_14014AE80 tPacket;
    tPacket.nCommand = 0x31;
    tPacket.nType = nType;
    tPacket.nValue = nValue;
    tPacket.nId = nId;
    sub_0000000140146840(&tPacket, sizeof(tPacket));
}

// D2Client server command handler: passes the packet's three ints (+0x01, +0x05, +0x09) to 0x140139420 (tail call).

#pragma pack(push, 1)
struct sub_000000014012DE30_Packet
{
    unsigned char nHeader;                           // +0x00
    int nValue1;                                     // +0x01
    int nValue2;                                     // +0x05
    int nValue3;                                     // +0x09
};
#pragma pack(pop)

void sub_0000000140139420(int nValue1, int nValue2, int nValue3);   // 0x0000000140139420

// 0x000000014012DE30
void sub_000000014012DE30(sub_000000014012DE30_Packet* pPacket)
{
    sub_0000000140139420(pPacket->nValue1, pPacket->nValue2, pPacket->nValue3);
}

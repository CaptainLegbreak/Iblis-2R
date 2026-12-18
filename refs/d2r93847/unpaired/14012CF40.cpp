// SCmd.cpp: copies the 7-byte packet and hands the copy to its handler (0x1401E3C00).

#pragma pack(push, 1)
struct sub_000000014012CF40_Packet
{
    int nValue0x00;                                  // +0x00
    short nValue0x04;                                // +0x04
    char nValue0x06;                                 // +0x06
};
#pragma pack(pop)

void sub_00000001401E3C00(sub_000000014012CF40_Packet* pPacket);   // 0x00000001401E3C00

// 0x000000014012CF40
void sub_000000014012CF40(const sub_000000014012CF40_Packet* pPacket)
{
    sub_000000014012CF40_Packet tPacket = *pPacket;
    sub_00000001401E3C00(&tPacket);
}

// SCmd.cpp: copies the 6-byte packet and hands the copy to its handler (0x1401C6A10).

#pragma pack(push, 1)
struct sub_000000014012DD20_Packet
{
    int nValue0x00;                                  // +0x00
    short nValue0x04;                                // +0x04
};
#pragma pack(pop)

void sub_00000001401C6A10(sub_000000014012DD20_Packet* pPacket);   // 0x00000001401C6A10

// 0x000000014012DD20
void sub_000000014012DD20(const sub_000000014012DD20_Packet* pPacket)
{
    sub_000000014012DD20_Packet tPacket = *pPacket;
    sub_00000001401C6A10(&tPacket);
}

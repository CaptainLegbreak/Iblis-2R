// SCmd.cpp: copies the 6-byte packet and hands the copy to its handler (0x140198D60).

#pragma pack(push, 1)
struct sub_000000014012C2E0_Packet
{
    int nValue0x00;                                  // +0x00
    short nValue0x04;                                // +0x04
};
#pragma pack(pop)

void sub_0000000140198D60(sub_000000014012C2E0_Packet* pPacket);   // 0x0000000140198D60

// 0x000000014012C2E0
void sub_000000014012C2E0(const sub_000000014012C2E0_Packet* pPacket)
{
    sub_000000014012C2E0_Packet tPacket = *pPacket;
    sub_0000000140198D60(&tPacket);
}

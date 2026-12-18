// SCmd.cpp: copies the 7-byte packet and hands the copy to its handler (0x14010F0D0).

#pragma pack(push, 1)
struct sub_000000014012CDD0_Packet
{
    int nValue0x00;                                  // +0x00
    short nValue0x04;                                // +0x04
    char nValue0x06;                                 // +0x06
};
#pragma pack(pop)

void sub_000000014010F0D0(sub_000000014012CDD0_Packet* pPacket);   // 0x000000014010F0D0

// 0x000000014012CDD0
void sub_000000014012CDD0(const sub_000000014012CDD0_Packet* pPacket)
{
    sub_000000014012CDD0_Packet tPacket = *pPacket;
    sub_000000014010F0D0(&tPacket);
}

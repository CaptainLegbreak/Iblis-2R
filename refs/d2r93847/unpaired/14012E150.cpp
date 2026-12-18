// SCmd.cpp: copies the 6-byte packet and hands the copy to its handler (0x14010F190).

#pragma pack(push, 1)
struct sub_000000014012E150_Packet
{
    int nValue0x00;                                  // +0x00
    short nValue0x04;                                // +0x04
};
#pragma pack(pop)

void sub_000000014010F190(sub_000000014012E150_Packet* pPacket);   // 0x000000014010F190

// 0x000000014012E150
void sub_000000014012E150(const sub_000000014012E150_Packet* pPacket)
{
    sub_000000014012E150_Packet tPacket = *pPacket;
    sub_000000014010F190(&tPacket);
}

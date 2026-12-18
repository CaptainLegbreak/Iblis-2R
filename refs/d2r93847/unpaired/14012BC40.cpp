// SCmd.cpp: copies the 7-byte packet and hands the copy to its handler (0x1401A40D0).

#pragma pack(push, 1)
struct sub_000000014012BC40_Packet
{
    int nValue0x00;                                  // +0x00
    short nValue0x04;                                // +0x04
    char nValue0x06;                                 // +0x06
};
#pragma pack(pop)

void sub_00000001401A40D0(sub_000000014012BC40_Packet* pPacket);   // 0x00000001401A40D0

// 0x000000014012BC40
void sub_000000014012BC40(const sub_000000014012BC40_Packet* pPacket)
{
    sub_000000014012BC40_Packet tPacket = *pPacket;
    sub_00000001401A40D0(&tPacket);
}

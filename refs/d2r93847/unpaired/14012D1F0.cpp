// 0x000000014012D1F0  D2Client\src\Game\SCmd.cpp: send a copy of a 17-byte packet
struct D2Packet17Strc
{
    unsigned char data[0x11];
};

void sub_00000001401EC1A0(D2Packet17Strc* pPacket);   // 0x00000001401EC1A0

// 0x000000014012D1F0
void sub_000000014012D1F0_SendPacket(const D2Packet17Strc* pPacket)
{
    D2Packet17Strc packet = *pPacket;
    sub_00000001401EC1A0(&packet);
}

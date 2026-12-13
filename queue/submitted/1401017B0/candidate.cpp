void sub_00000001401761F0(int nIndex, int nValue);   // 0x00000001401761F0
extern int g_0000000141D705CC;               // 0x0000000141D705CC
extern unsigned short g_000000014198C8A4;    // 0x000000014198C8A4

#pragma pack(push, 1)
struct Packet_1401017B0
{
    unsigned char nCmd;      // 0x00
    unsigned short nId;      // 0x01
    int nValue;              // 0x03
};
#pragma pack(pop)

// Stores the packet's values and resets five entries when the id is unset.
// 0x00000001401017B0
void sub_00000001401017B0(Packet_1401017B0* pPacket)
{
    int nValue = pPacket->nValue;
    unsigned short nId = pPacket->nId;
    g_000000014198C8A4 = nId;
    g_0000000141D705CC = nValue;
    if (nId == 0xFFFF)
    {
        sub_00000001401761F0(0xB, 0);
        sub_00000001401761F0(8, 0);
        sub_00000001401761F0(0x18, 0);
        sub_00000001401761F0(0x15, 0);
        sub_00000001401761F0(0x2B, 0);
    }
}

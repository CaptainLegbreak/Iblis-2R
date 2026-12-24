void sub_00000001401475E0(int nIndex, int nValue);   // 0x00000001401475E0
extern int g_0000000141C813C0;               // 0x0000000141C813C0
extern unsigned short g_000000014189D814;    // 0x000000014189D814

#pragma pack(push, 1)
struct Packet_1400E5620
{
    unsigned char nCmd;      // 0x00
    unsigned short nId;      // 0x01
    int nValue;              // 0x03
};
#pragma pack(pop)

// Stores the packet's values and resets five entries when the id is unset.
// 0x00000001400E5620
void sub_00000001400E5620(Packet_1400E5620* pPacket)
{
    int nValue = pPacket->nValue;
    unsigned short nId = pPacket->nId;
    g_000000014189D814 = nId;
    g_0000000141C813C0 = nValue;
    if (nId == 0xFFFF)
    {
        sub_00000001401475E0(0xB, 0);
        sub_00000001401475E0(8, 0);
        sub_00000001401475E0(0x18, 0);
        sub_00000001401475E0(0x15, 0);
        sub_00000001401475E0(0x2B, 0);
    }
}

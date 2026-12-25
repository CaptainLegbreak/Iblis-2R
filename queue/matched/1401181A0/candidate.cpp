struct Object_140114C80;
void sub_0000000140114C80(Object_140114C80* pObject);   // 0x0000000140114C80
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50
extern Object_140114C80* g_0000000141DEAAD8;   // 0x0000000141DEAAD8
extern int g_0000000141DEAB70;   // 0x0000000141DEAB70
extern unsigned short g_0000000141DEAB58;   // 0x0000000141DEAB58
extern int g_0000000141DEAB4C;   // 0x0000000141DEAB4C

#pragma pack(push, 1)
struct Packet_1401181A0
{
    unsigned char nId;                      // 0x00
    unsigned char nKind;                    // 0x01
    unsigned short nValue;                  // 0x02
    int nUnitId;                            // 0x04
};
#pragma pack(pop)

// Drops the open object and tells the server so when it was asked for.
// 0x00000001401181A0
void sub_00000001401181A0()
{
    if (g_0000000141DEAAD8)
    {
        sub_0000000140114C80(g_0000000141DEAAD8);
        g_0000000141DEAAD8 = nullptr;
    }
    if (g_0000000141DEAB70)
    {
        Packet_1401181A0 tPacket;
        tPacket.nId = 0x31;
        tPacket.nKind = 2;
        tPacket.nValue = g_0000000141DEAB58;
        tPacket.nUnitId = g_0000000141DEAB4C;
        sub_0000000140120D50(&tPacket, sizeof(tPacket));
        g_0000000141DEAB70 = 0;
    }
}

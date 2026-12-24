// Handles the setup packet: stores its byte and dword in globals, maps its mode (1-3, else 0) into the settings, then refreshes and sets the ready flag.
#pragma pack(push, 1)
struct Packet_1400DE030
{
    unsigned char nCmd;                     // 0x00
    unsigned char nValue;                   // 0x01
    unsigned int nData;                     // 0x02
    unsigned char nMode;                    // 0x06
    unsigned char nLevel;                   // 0x07
};
#pragma pack(pop)

struct Settings_1400DE030
{
    char unk0x00[0x5C];
    unsigned char nMode;                    // 0x5C
    char pad5D[0x3];
    int nLevel;                             // 0x60
    int n64;                                // 0x64
};

extern unsigned char g_0000000141C79044;   // 0x0000000141C79044
extern unsigned int g_0000000141DEBBDC;   // 0x0000000141DEBBDC
extern Settings_1400DE030* g_0000000141D22448;   // 0x0000000141D22448
extern bool g_00000001418E548C;   // 0x00000001418E548C
void sub_000000014008A720();   // 0x000000014008A720

// 0x00000001400DE030
void sub_00000001400DE030(Packet_1400DE030* pPacket)
{
    g_0000000141C79044 = pPacket->nValue;
    unsigned char nMode;
    switch (pPacket->nMode)
    {
    case 1: nMode = 1; break;
    case 2: nMode = 2; break;
    case 3: nMode = 3; break;
    default: nMode = 0; break;
    }
    g_0000000141DEBBDC = pPacket->nData;
    g_0000000141D22448->nMode = nMode;
    g_0000000141D22448->nLevel = pPacket->nLevel;
    g_0000000141D22448->n64 = 0;
    sub_000000014008A720();
    g_00000001418E548C = true;
}

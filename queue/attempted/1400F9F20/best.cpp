// Handles the setup packet: stores its byte and dword in globals, maps its mode (1-3, else 0) into the settings, then refreshes and sets the ready flag.
#pragma pack(push, 1)
struct Packet_1400F9F20
{
    unsigned char nCmd;                     // 0x00
    unsigned char nValue;                   // 0x01
    unsigned int nData;                     // 0x02
    unsigned char nMode;                    // 0x06
    unsigned char nLevel;                   // 0x07
};
#pragma pack(pop)

struct Settings_1400F9F20
{
    char unk0x00[0x5C];
    unsigned char nMode;                    // 0x5C
    char pad5D[0x3];
    int nLevel;                             // 0x60
    int n64;                                // 0x64
};

extern unsigned char g_0000000141D68268;   // 0x0000000141D68268
extern unsigned int g_0000000141EDAE44;   // 0x0000000141EDAE44
extern Settings_1400F9F20* g_0000000141E11688;   // 0x0000000141E11688
extern bool g_00000001419D446C;   // 0x00000001419D446C
void sub_000000014009AE40();   // 0x000000014009AE40

// 0x00000001400F9F20
void sub_00000001400F9F20(Packet_1400F9F20* pPacket)
{
    g_0000000141D68268 = pPacket->nValue;
    unsigned char nMode;
    switch (pPacket->nMode)
    {
    case 1: nMode = 1; break;
    case 2: nMode = 2; break;
    case 3: nMode = 3; break;
    default: nMode = 0; break;
    }
    g_0000000141EDAE44 = pPacket->nData;
    g_0000000141E11688->nMode = nMode;
    g_0000000141E11688->nLevel = pPacket->nLevel;
    g_0000000141E11688->n64 = 0;
    sub_000000014009AE40();
    g_00000001419D446C = true;
}

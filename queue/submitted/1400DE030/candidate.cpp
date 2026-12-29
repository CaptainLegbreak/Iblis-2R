struct Settings_077F30
{
    char a00[0x5C];
    unsigned char nMode;                    // 0x5C
    char pad5D[0x03];
    int n60;                                // 0x60
    int n64;                                // 0x64
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern bool g_0000000141C79044;   // 0x0000000141C79044
extern int g_0000000141DEBBDC;   // 0x0000000141DEBBDC
extern bool g_00000001418E548C;   // 0x00000001418E548C
void sub_000000014008A720();   // 0x000000014008A720

#pragma pack(push, 1)
struct Packet_1400DE030
{
    unsigned char nId;                      // 0x00
    bool bFirst;                            // 0x01
    int nFlags;                             // 0x02
    unsigned char nMode;                    // 0x06
    unsigned char nLadder;                  // 0x07
};
#pragma pack(pop)

static __forceinline unsigned char GetGameMode(int nMode)
{
    switch (nMode)
    {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    default:
        return 0;
    }
}
static __forceinline void SetGameMode(unsigned char nMode) { g_0000000141D22448->nMode = nMode; }
static __forceinline void SetGameLadder(int nLadder, int nOther) { g_0000000141D22448->n60 = nLadder; g_0000000141D22448->n64 = nOther; }

// The first packet of a game: takes over a flag, its kind and its flags.
// 0x00000001400DE030
void sub_00000001400DE030(const Packet_1400DE030* pPacket)
{
    const bool bFirst = pPacket->bFirst;
    const int nPacketMode = pPacket->nMode;
    const int nFlags = pPacket->nFlags;
    g_0000000141C79044 = bFirst;
    const unsigned char nMode = GetGameMode(nPacketMode);
    g_0000000141DEBBDC = nFlags;
    SetGameMode(nMode);
    SetGameLadder(pPacket->nLadder, 0);
    sub_000000014008A720();
    g_00000001418E548C = true;
}

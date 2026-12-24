#pragma pack(push, 1)
// The packet's body, kept as it came.
struct Packet_1400E1EA0
{
    unsigned char aData[15];
};
#pragma pack(pop)

void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
void sub_000000014014BD00();   // 0x000000014014BD00
void sub_000000014014C1F0();   // 0x000000014014C1F0

struct Entry_14014E590
{
    char pad00[0x38];
    int nState;                             // 0x38
    char pad3C[4];
};
struct Owner;
struct Entry;
Entry* sub_000000014014E590(Owner* pSelf);   // 0x000000014014E590
struct Entry_14014E640
{
    char pad00[0x40];
    int nState;                             // 0x40
};
Entry* sub_000000014014E640(Owner* pSelf);   // 0x000000014014E640
struct Manager_C84210
{
    char pad0000[0x13B8];
    char aFirst[0x280];                     // 0x13B8
    char aSecond[8];                        // 0x1638
};
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
void sub_0000000140C1A160(unsigned long long nIndex);   // 0x0000000140C1A160

extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern Packet_1400E1EA0 g_0000000141DEBD6C;   // 0x0000000141DEBD6C

// Keeps the packet and passes it to the open window; without one its third byte says which of two notices to post.
// 0x00000001400E1EA0
void sub_00000001400E1EA0(const Packet_1400E1EA0* pPacket)
{
    Packet_1400E1EA0 tPacket = *pPacket;
    g_0000000141DEBD6C = tPacket;
    if (g_0000000141DEBC34 == 4)
    {
        sub_000000014014BD00();
    }
    else if (g_0000000141DEBC34 == 7)
    {
        sub_000000014014C1F0();
    }
    else if (tPacket.aData[2] == 1)
    {
        sub_00000001400F0180(0xDD, nullptr, nullptr, nullptr, false);
        ((Entry_14014E590*)sub_000000014014E590((Owner*)sub_0000000140C088E0()->aSecond))->nState = 2;
        sub_0000000140C1A160(0x17);
    }
    else if (tPacket.aData[2] == 0)
    {
        ((Entry_14014E640*)sub_000000014014E640((Owner*)sub_0000000140C088E0()->aFirst))->nState = 2;
        sub_0000000140C1A160(0x16);
    }
}

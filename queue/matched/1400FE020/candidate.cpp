#pragma pack(push, 1)
// The packet's body, kept as it came.
struct Packet_1400FE020
{
    unsigned char aData[15];
};
#pragma pack(pop)

void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
void sub_000000014017DE90();   // 0x000000014017DE90
void sub_000000014017E3D0();   // 0x000000014017E3D0

struct Entry_140182EF0
{
    char pad00[0x38];
    int nState;                             // 0x38
    char pad3C[4];
};
struct Owner;
struct Entry;
Entry* sub_0000000140182EF0(Owner* pSelf);   // 0x0000000140182EF0
struct Entry_140182FA0
{
    char pad00[0x40];
    int nState;                             // 0x40
};
Entry* sub_0000000140182FA0(Owner* pSelf);   // 0x0000000140182FA0
struct Manager_C84210
{
    char pad0000[0x13B8];
    char aFirst[0x280];                     // 0x13B8
    char aSecond[8];                        // 0x1638
};
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
void sub_0000000140C95A90(unsigned long long nIndex);   // 0x0000000140C95A90

extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4
extern Packet_1400FE020 g_0000000141EDAFDC;   // 0x0000000141EDAFDC

// Keeps the packet and passes it to the open window; without one its third byte says which of two notices to post.
// 0x00000001400FE020
void sub_00000001400FE020(const Packet_1400FE020* pPacket)
{
    Packet_1400FE020 tPacket = *pPacket;
    g_0000000141EDAFDC = tPacket;
    if (g_0000000141EDAEA4 == 4)
    {
        sub_000000014017DE90();
    }
    else if (g_0000000141EDAEA4 == 7)
    {
        sub_000000014017E3D0();
    }
    else if (tPacket.aData[2] == 1)
    {
        sub_000000014010F530(0xDD, nullptr, nullptr, nullptr, false);
        ((Entry_140182EF0*)sub_0000000140182EF0((Owner*)sub_0000000140C84210()->aSecond))->nState = 2;
        sub_0000000140C95A90(0x17);
    }
    else if (tPacket.aData[2] == 0)
    {
        ((Entry_140182FA0*)sub_0000000140182FA0((Owner*)sub_0000000140C84210()->aFirst))->nState = 2;
        sub_0000000140C95A90(0x16);
    }
}

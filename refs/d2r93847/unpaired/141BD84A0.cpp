// The pointer at +0x148 of the block 0x141BD8410 returns.

struct ProfilerThreadBlock_8410
{
    char _unk0x00[0x148];
    void* pField148;                    // +0x148
};

ProfilerThreadBlock_8410* sub_0000000141BD8410();   // 0x0000000141BD8410

// 0x0000000141BD84A0
void* sub_0000000141BD84A0()
{
    return sub_0000000141BD8410()->pField148;
}

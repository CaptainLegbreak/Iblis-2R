// The pointer at +0x158 of the block 0x141BD8410 returns.

struct ProfilerThreadBlock_8410
{
    char _unk0x00[0x158];
    void* pField158;                    // +0x158
};

ProfilerThreadBlock_8410* sub_0000000141BD8410();   // 0x0000000141BD8410

// 0x0000000141BD8480
void* sub_0000000141BD8480()
{
    return sub_0000000141BD8410()->pField158;
}

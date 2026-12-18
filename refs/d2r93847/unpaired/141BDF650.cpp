// The pointer at +0x1F0 of the block 0x141BDF4A0 returns.

struct ProfilerThreadBlock_F4A0
{
    char _unk0x00[0x1F0];
    void* pField1F0;                    // +0x1F0
};

ProfilerThreadBlock_F4A0* sub_0000000141BDF4A0();   // 0x0000000141BDF4A0

// 0x0000000141BDF650
void* sub_0000000141BDF650()
{
    return sub_0000000141BDF4A0()->pField1F0;
}

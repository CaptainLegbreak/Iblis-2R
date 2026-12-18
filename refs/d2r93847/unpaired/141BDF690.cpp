// The pointer at +0x1E8 of the block 0x141BDF4A0 returns.

struct ProfilerThreadBlock_F4A0
{
    char _unk0x00[0x1E8];
    void* pField1E8;                    // +0x1E8
};

ProfilerThreadBlock_F4A0* sub_0000000141BDF4A0();   // 0x0000000141BDF4A0

// 0x0000000141BDF690
void* sub_0000000141BDF690()
{
    return sub_0000000141BDF4A0()->pField1E8;
}

// The member at +0x1C8 of the block 0x141BDF4A0 returns.

struct ProfilerThreadBlock_F4A0
{
    char _unk0x00[0x1C8];
    char tField1C8;                    // +0x1C8
};

ProfilerThreadBlock_F4A0* sub_0000000141BDF4A0();   // 0x0000000141BDF4A0

// 0x0000000141BDF610
void* sub_0000000141BDF610()
{
    return &sub_0000000141BDF4A0()->tField1C8;
}

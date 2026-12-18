// The member at +0x10 of the block 0x141BDF4A0 returns.

struct ProfilerThreadBlock_F4A0
{
    char _unk0x00[0x10];
    char tField10;                    // +0x10
};

ProfilerThreadBlock_F4A0* sub_0000000141BDF4A0();   // 0x0000000141BDF4A0

// 0x0000000141BDF5F0
void* sub_0000000141BDF5F0()
{
    return &sub_0000000141BDF4A0()->tField10;
}

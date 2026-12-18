// The member at +0xE8 of the block 0x141BDF4A0 returns.

struct ProfilerThreadBlock_F4A0
{
    char _unk0x00[0xE8];
    char tFieldE8;                    // +0xE8
};

ProfilerThreadBlock_F4A0* sub_0000000141BDF4A0();   // 0x0000000141BDF4A0

// 0x0000000141BDF630
void* sub_0000000141BDF630()
{
    return &sub_0000000141BDF4A0()->tFieldE8;
}

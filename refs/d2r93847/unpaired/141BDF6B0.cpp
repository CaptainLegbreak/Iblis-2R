// Builds the result (0x141C029A0) from the key and the member at +0xE8 of the block 0x141BDF4A0 returns; the
// object itself is not used. A member returning a class by value through the hidden result pointer.

struct sub_0000000141C09040_Result
{
    sub_0000000141C09040_Result(void* pKey, void* pValue);   // 0x0000000141C029A0

    void* a;
    void* b;
};

struct ProfilerThreadBlock_F4A0
{
    char _unk0x00[0xE8];
    char tFieldE8;                                  // +0xE8
};

ProfilerThreadBlock_F4A0* sub_0000000141BDF4A0();   // 0x0000000141BDF4A0

struct sub_0000000141BDF6B0_Object
{
    sub_0000000141C09040_Result sub_0000000141BDF6B0(void* pKey);
};

// 0x0000000141BDF6B0
sub_0000000141C09040_Result sub_0000000141BDF6B0_Object::sub_0000000141BDF6B0(void* pKey)
{
    return sub_0000000141C09040_Result(pKey, &sub_0000000141BDF4A0()->tFieldE8);
}

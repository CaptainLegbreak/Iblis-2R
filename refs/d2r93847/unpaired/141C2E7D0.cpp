void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141C2E7D0_Object
{
    sub_0000000141C2E7D0_Object();   // 0x0000000141C2E2C0

    char _unk0x00[0x18];
};

// 0x0000000141C2E7D0
sub_0000000141C2E7D0_Object* sub_0000000141C2E7D0()
{
    return new sub_0000000141C2E7D0_Object;
}

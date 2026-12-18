void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141AA15B0_Object
{
    sub_0000000141AA15B0_Object();   // 0x0000000141A969C0

    char _unk0x00[0x98];
};

// 0x0000000141AA15B0
sub_0000000141AA15B0_Object* sub_0000000141AA15B0()
{
    return new sub_0000000141AA15B0_Object;
}

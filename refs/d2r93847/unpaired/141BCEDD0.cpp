void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141BCEDD0_Object
{
    sub_0000000141BCEDD0_Object();   // 0x0000000141BCE910

    char _unk0x00[0x50];
};

// 0x0000000141BCEDD0
sub_0000000141BCEDD0_Object* sub_0000000141BCEDD0()
{
    return new sub_0000000141BCEDD0_Object;
}

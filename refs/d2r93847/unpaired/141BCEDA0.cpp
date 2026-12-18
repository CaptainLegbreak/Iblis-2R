void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141BCEDA0_Object
{
    sub_0000000141BCEDA0_Object();   // 0x0000000141BCE880

    char _unk0x00[0x68];
};

// 0x0000000141BCEDA0
sub_0000000141BCEDA0_Object* sub_0000000141BCEDA0()
{
    return new sub_0000000141BCEDA0_Object;
}

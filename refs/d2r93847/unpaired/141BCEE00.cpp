void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141BCEE00_Object
{
    sub_0000000141BCEE00_Object();   // 0x0000000141BCE990

    char _unk0x00[0x50];
};

// 0x0000000141BCEE00
sub_0000000141BCEE00_Object* sub_0000000141BCEE00()
{
    return new sub_0000000141BCEE00_Object;
}

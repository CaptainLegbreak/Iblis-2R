void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141BCEE30_Object
{
    sub_0000000141BCEE30_Object();   // 0x0000000141BCEA10

    char _unk0x00[0x50];
};

// 0x0000000141BCEE30
sub_0000000141BCEE30_Object* sub_0000000141BCEE30()
{
    return new sub_0000000141BCEE30_Object;
}

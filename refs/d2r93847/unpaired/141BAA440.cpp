void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141BAA440_Object
{
    sub_0000000141BAA440_Object();   // 0x0000000141BA7D40

    char _unk0x00[0x70];
};

// 0x0000000141BAA440
sub_0000000141BAA440_Object* sub_0000000141BAA440()
{
    return new sub_0000000141BAA440_Object;
}

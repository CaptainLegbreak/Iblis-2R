void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141925940_Object
{
    sub_0000000141925940_Object();   // 0x0000000141923440

    char _unk0x00[0x28];
};

// 0x0000000141925940
sub_0000000141925940_Object* sub_0000000141925940()
{
    return new sub_0000000141925940_Object;
}

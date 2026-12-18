void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141AA12D0_Object
{
    sub_0000000141AA12D0_Object();   // 0x0000000141A967D0

    char _unk0x00[0xA8];
};

// 0x0000000141AA12D0
sub_0000000141AA12D0_Object* sub_0000000141AA12D0()
{
    return new sub_0000000141AA12D0_Object;
}

void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141908EF0_Object
{
    sub_0000000141908EF0_Object();   // 0x0000000141905C60

    char _unk0x00[0x28];
};

// 0x0000000141908EF0
sub_0000000141908EF0_Object* sub_0000000141908EF0()
{
    return new sub_0000000141908EF0_Object;
}

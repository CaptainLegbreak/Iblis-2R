void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141BAA470_Object
{
    sub_0000000141BAA470_Object();   // 0x0000000141BA7DA0

    char _unk0x00[0x88];
};

// 0x0000000141BAA470
sub_0000000141BAA470_Object* sub_0000000141BAA470()
{
    return new sub_0000000141BAA470_Object;
}

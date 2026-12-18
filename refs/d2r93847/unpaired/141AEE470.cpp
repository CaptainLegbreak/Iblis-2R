void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141AEE470_Object
{
    sub_0000000141AEE470_Object();   // 0x0000000141AECFF0

    char _unk0x00[0x98];
};

// 0x0000000141AEE470
sub_0000000141AEE470_Object* sub_0000000141AEE470()
{
    return new sub_0000000141AEE470_Object;
}

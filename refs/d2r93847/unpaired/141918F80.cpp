void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141918F80_Object
{
    sub_0000000141918F80_Object();   // 0x0000000141915EB0

    char _unk0x00[0x38];
};

// 0x0000000141918F80
sub_0000000141918F80_Object* sub_0000000141918F80()
{
    return new sub_0000000141918F80_Object;
}

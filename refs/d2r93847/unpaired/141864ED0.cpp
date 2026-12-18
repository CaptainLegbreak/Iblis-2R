void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141864ED0_Object
{
    sub_0000000141864ED0_Object();   // 0x0000000141863660

    char _unk0x00[0x28];
};

// 0x0000000141864ED0
sub_0000000141864ED0_Object* sub_0000000141864ED0()
{
    return new sub_0000000141864ED0_Object;
}

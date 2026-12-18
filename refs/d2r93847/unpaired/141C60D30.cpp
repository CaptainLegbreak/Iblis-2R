void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141C60D30_Object
{
    sub_0000000141C60D30_Object();   // 0x0000000141C5F2A0

    char _unk0x00[0x118];
};

// 0x0000000141C60D30
sub_0000000141C60D30_Object* sub_0000000141C60D30()
{
    return new sub_0000000141C60D30_Object;
}

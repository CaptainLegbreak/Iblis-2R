void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141B34000_Object
{
    sub_0000000141B34000_Object();   // 0x0000000141B28180

    char _unk0x00[0xB8];
};

// 0x0000000141B34000
sub_0000000141B34000_Object* sub_0000000141B34000()
{
    return new sub_0000000141B34000_Object;
}

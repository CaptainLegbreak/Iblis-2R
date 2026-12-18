void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141268180_Object
{
    sub_0000000141268180_Object();   // 0x00000001412641F0

    char _unk0x00[0x88];
};

// 0x0000000141268180
sub_0000000141268180_Object* sub_0000000141268180()
{
    return new sub_0000000141268180_Object;
}

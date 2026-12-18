void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_000000014136D5D0_Object
{
    sub_000000014136D5D0_Object();   // 0x000000014136BEB0

    char _unk0x00[0x80];
};

// 0x000000014136D5D0
sub_000000014136D5D0_Object* sub_000000014136D5D0()
{
    return new sub_000000014136D5D0_Object;
}

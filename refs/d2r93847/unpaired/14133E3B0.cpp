void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_000000014133E3B0_Object
{
    sub_000000014133E3B0_Object();   // 0x000000014133C460

    char _unk0x00[0x88];
};

// 0x000000014133E3B0
sub_000000014133E3B0_Object* sub_000000014133E3B0()
{
    return new sub_000000014133E3B0_Object;
}

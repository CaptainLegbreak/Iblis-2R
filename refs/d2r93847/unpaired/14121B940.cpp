void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_000000014121B940_Object
{
    sub_000000014121B940_Object();   // 0x000000014121DA40

    char _unk0x00[0x110];
};

// 0x000000014121B940
sub_000000014121B940_Object* sub_000000014121B940()
{
    return new sub_000000014121B940_Object;
}

void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_000000014121B970_Object
{
    sub_000000014121B970_Object();   // 0x000000014121CD70

    char _unk0x00[0x108E0];
};

// 0x000000014121B970
sub_000000014121B970_Object* sub_000000014121B970()
{
    return new sub_000000014121B970_Object;
}

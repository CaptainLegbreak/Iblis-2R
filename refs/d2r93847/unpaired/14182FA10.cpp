void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_000000014182FA10_Object
{
    sub_000000014182FA10_Object();   // 0x000000014181EC80

    char _unk0x00[0x28];
};

// 0x000000014182FA10
sub_000000014182FA10_Object* sub_000000014182FA10()
{
    return new sub_000000014182FA10_Object;
}

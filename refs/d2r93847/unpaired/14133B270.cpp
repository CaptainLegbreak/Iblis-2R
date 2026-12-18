void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_000000014133B270_Object
{
    sub_000000014133B270_Object();   // 0x0000000141339000

    char _unk0x00[0x80];
};

// 0x000000014133B270
sub_000000014133B270_Object* sub_000000014133B270()
{
    return new sub_000000014133B270_Object;
}

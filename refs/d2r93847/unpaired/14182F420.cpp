void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_000000014182F420_Object
{
    sub_000000014182F420_Object();   // 0x000000014181E890

    char _unk0x00[0x88];
};

// 0x000000014182F420
sub_000000014182F420_Object* sub_000000014182F420()
{
    return new sub_000000014182F420_Object;
}

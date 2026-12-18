void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141AE6430_Object
{
    sub_0000000141AE6430_Object();   // 0x0000000141AE5E70

    char _unk0x00[0x50];
};

// 0x0000000141AE6430
sub_0000000141AE6430_Object* sub_0000000141AE6430()
{
    return new sub_0000000141AE6430_Object;
}

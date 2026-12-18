void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141A93680_Object
{
    sub_0000000141A93680_Object();   // 0x0000000141A8A9B0

    char _unk0x00[0x50];
};

// 0x0000000141A93680
sub_0000000141A93680_Object* sub_0000000141A93680()
{
    return new sub_0000000141A93680_Object;
}

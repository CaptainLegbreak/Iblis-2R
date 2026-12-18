void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141A87510_Object
{
    sub_0000000141A87510_Object();   // 0x0000000141A84290

    char _unk0x00[0x90];
};

// 0x0000000141A87510
sub_0000000141A87510_Object* sub_0000000141A87510()
{
    return new sub_0000000141A87510_Object;
}

void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141A93580_Object
{
    sub_0000000141A93580_Object();   // 0x0000000141A8A8A0

    char _unk0x00[0xB8];
};

// 0x0000000141A93580
sub_0000000141A93580_Object* sub_0000000141A93580()
{
    return new sub_0000000141A93580_Object;
}

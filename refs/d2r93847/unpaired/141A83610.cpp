void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141A83610_Object
{
    sub_0000000141A83610_Object();   // 0x0000000141A80B90

    char _unk0x00[0x68];
};

// 0x0000000141A83610
sub_0000000141A83610_Object* sub_0000000141A83610()
{
    return new sub_0000000141A83610_Object;
}

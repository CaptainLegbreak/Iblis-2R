void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141AA1760_Object
{
    sub_0000000141AA1760_Object();   // 0x0000000141A96BA0

    char _unk0x00[0x68];
};

// 0x0000000141AA1760
sub_0000000141AA1760_Object* sub_0000000141AA1760()
{
    return new sub_0000000141AA1760_Object;
}

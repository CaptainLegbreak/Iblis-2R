void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141BA5F70_Object
{
    sub_0000000141BA5F70_Object();   // 0x0000000141BA44A0

    char _unk0x00[0xA8];
};

// 0x0000000141BA5F70
sub_0000000141BA5F70_Object* sub_0000000141BA5F70()
{
    return new sub_0000000141BA5F70_Object;
}

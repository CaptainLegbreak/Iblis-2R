void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141B34290_Object
{
    sub_0000000141B34290_Object();   // 0x0000000141B283E0

    char _unk0x00[0xD0];
};

// 0x0000000141B34290
sub_0000000141B34290_Object* sub_0000000141B34290()
{
    return new sub_0000000141B34290_Object;
}

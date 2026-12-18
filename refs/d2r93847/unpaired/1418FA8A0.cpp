void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_00000001418FA8A0_Object
{
    sub_00000001418FA8A0_Object();   // 0x00000001418F6ED0

    char _unk0x00[0xD0];
};

// 0x00000001418FA8A0
sub_00000001418FA8A0_Object* sub_00000001418FA8A0()
{
    return new sub_00000001418FA8A0_Object;
}

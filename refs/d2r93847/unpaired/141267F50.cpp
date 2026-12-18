void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141267F50_Object
{
    sub_0000000141267F50_Object();   // 0x0000000141264130

    char _unk0x00[0x28];
};

// 0x0000000141267F50
sub_0000000141267F50_Object* sub_0000000141267F50()
{
    return new sub_0000000141267F50_Object;
}

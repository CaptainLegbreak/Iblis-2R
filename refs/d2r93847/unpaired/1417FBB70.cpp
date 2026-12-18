void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_00000001417FBB70_Object
{
    sub_00000001417FBB70_Object();   // 0x00000001417FC000

    char _unk0x00[0xD0];
};

// 0x00000001417FBB70
sub_00000001417FBB70_Object* sub_00000001417FBB70()
{
    return new sub_00000001417FBB70_Object;
}

void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141AC70E0_Object
{
    sub_0000000141AC70E0_Object();   // 0x0000000141AC5840

    char _unk0x00[0x78];
};

// 0x0000000141AC70E0
sub_0000000141AC70E0_Object* sub_0000000141AC70E0()
{
    return new sub_0000000141AC70E0_Object;
}

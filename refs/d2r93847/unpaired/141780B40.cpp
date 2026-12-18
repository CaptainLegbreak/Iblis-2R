// Returns, by value, an object 0x140076190 builds from the pair at +0x18.

struct sub_0000000141780B40_Result
{
    void* pValue;                                    // +0x00

    sub_0000000141780B40_Result(void* pFirst, void* pSecond);   // 0x0000000140076190
};

struct sub_0000000141780B40_Object
{
    char _unk0x00[0x18];
    void* pFirst;                                    // +0x18
    void* pSecond;                                   // +0x20

    sub_0000000141780B40_Result Get();
};

// 0x0000000141780B40
sub_0000000141780B40_Result sub_0000000141780B40_Object::Get()
{
    return sub_0000000141780B40_Result(pFirst, pSecond);
}

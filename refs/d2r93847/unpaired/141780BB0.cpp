// Returns, by value, an object 0x140076190 builds from the pair at +0x40.

struct sub_0000000141780BB0_Result
{
    void* pValue;                                    // +0x00

    sub_0000000141780BB0_Result(void* pFirst, void* pSecond);   // 0x0000000140076190
};

struct sub_0000000141780BB0_Object
{
    char _unk0x00[0x40];
    void* pFirst;                                    // +0x40
    void* pSecond;                                   // +0x48

    sub_0000000141780BB0_Result Get();
};

// 0x0000000141780BB0
sub_0000000141780BB0_Result sub_0000000141780BB0_Object::Get()
{
    return sub_0000000141780BB0_Result(pFirst, pSecond);
}

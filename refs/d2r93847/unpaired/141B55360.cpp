// Returns, by value, an object 0x140076190 builds from the pair at +0x50.

struct sub_0000000141B55360_Result
{
    void* pValue;                                    // +0x00

    sub_0000000141B55360_Result(void* pFirst, void* pSecond);   // 0x0000000140076190
};

struct sub_0000000141B55360_Object
{
    char _unk0x00[0x50];
    void* pFirst;                                    // +0x50
    void* pSecond;                                   // +0x58

    sub_0000000141B55360_Result Get();
};

// 0x0000000141B55360
sub_0000000141B55360_Result sub_0000000141B55360_Object::Get()
{
    return sub_0000000141B55360_Result(pFirst, pSecond);
}

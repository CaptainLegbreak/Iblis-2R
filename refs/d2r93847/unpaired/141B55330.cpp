// Returns, by value, an object 0x140076190 builds from the pair at +0x28.

struct sub_0000000141B55330_Result
{
    void* pValue;                                    // +0x00

    sub_0000000141B55330_Result(void* pFirst, void* pSecond);   // 0x0000000140076190
};

struct sub_0000000141B55330_Object
{
    char _unk0x00[0x28];
    void* pFirst;                                    // +0x28
    void* pSecond;                                   // +0x30

    sub_0000000141B55330_Result Get();
};

// 0x0000000141B55330
sub_0000000141B55330_Result sub_0000000141B55330_Object::Get()
{
    return sub_0000000141B55330_Result(pFirst, pSecond);
}

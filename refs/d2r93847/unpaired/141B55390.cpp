// Returns, by value, an object 0x140076190 builds from this pair's two halves.

struct sub_0000000141B55390_Result
{
    void* pValue;                                    // +0x00

    sub_0000000141B55390_Result(void* pFirst, void* pSecond);   // 0x0000000140076190
};

struct sub_0000000141B55390_Pair
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08

    sub_0000000141B55390_Result Make();
};

// 0x0000000141B55390
sub_0000000141B55390_Result sub_0000000141B55390_Pair::Make()
{
    return sub_0000000141B55390_Result(pFirst, pSecond);
}

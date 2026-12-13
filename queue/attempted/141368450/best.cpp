struct Pair_141368450;
void sub_000000014005CDA0(void* pOut, void* pFirst, void* pSecond);   // 0x000000014005CDA0

struct Source_141368450
{
    char pad00[0x30];
    void* pFirst;                                  // 0x30
    void* pSecond;                                 // 0x38
};

// Arxan-obfuscated in the image: junk bytes sit between the prologue and this tail.
// 0x0000000141368450
void* sub_0000000141368450(Source_141368450* pSource, void* pOut)
{
    sub_000000014005CDA0(pOut, pSource->pSecond, pSource->pFirst);
    return pOut;
}

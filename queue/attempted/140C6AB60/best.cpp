typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { char m128i_i8[16]; long long m128i_i64[2]; } __m128i;
// When enabled, forwards the target and copies of its two 16-byte values to 0x140C6B1B0.
struct Value_140C6AB60
{
    long long a;
    long long b;
};
union Wide_140C6AB60
{
    Value_140C6AB60 t;
    __m128i v;
};
struct Call_140C6AB60
{
    void* pTarget;
    Value_140C6AB60* pFirst;                    // 0x08
    Value_140C6AB60* pSecond;                   // 0x10
    bool bEnabled;                              // 0x18
};

void sub_0000000140C6B1B0(void* pTarget, __m128i tFirst, __m128i tSecond);   // 0x0000000140C6B1B0

// 0x0000000140C6AB60
void sub_0000000140C6AB60(Call_140C6AB60* pCall)
{
    if (pCall->bEnabled)
    {
        Wide_140C6AB60 tSecond;
        tSecond.t = *pCall->pSecond;
        Wide_140C6AB60 tFirst;
        tFirst.t = *pCall->pFirst;
        sub_0000000140C6B1B0(pCall->pTarget, tFirst.v, tSecond.v);
    }
}

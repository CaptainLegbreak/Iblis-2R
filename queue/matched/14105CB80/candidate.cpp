struct sub_000000014105CB80_Object
{
    char pad0x00[0x0C];
    float aNormal[3]; // 0x0C
};

// 0x000000014105C7A0
bool sub_000000014105C7A0(sub_000000014105CB80_Object* pThis, float fArg, const float* pDirection);

// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x000000014105CB80
bool sub_000000014105CB80(sub_000000014105CB80_Object* pThis, float fArg, const float* pDirection, long long u3_, long long u4_)
{
    float fDot = 0.0f;
    const float* pA = pDirection;
    const float* pB = pThis->aNormal;
    for (int i = 0; i < 3; ++i)
    {
        fDot += *pA++ * *pB++;
    }
    if (fDot >= 0.0f)
    {
        return false;
    }
    return sub_000000014105C7A0(pThis, fArg, pDirection);
}

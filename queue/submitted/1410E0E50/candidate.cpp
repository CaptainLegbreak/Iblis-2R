struct sub_00000001410E0E50_Object
{
    char pad0x00[0x0C];
    float aNormal[3]; // 0x0C
};

// 0x00000001410E0A70
bool sub_00000001410E0A70(sub_00000001410E0E50_Object* pThis, float fArg, const float* pDirection);

// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x00000001410E0E50
bool sub_00000001410E0E50(sub_00000001410E0E50_Object* pThis, float fArg, const float* pDirection, long long u3_, long long u4_)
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
    return sub_00000001410E0A70(pThis, fArg, pDirection);
}

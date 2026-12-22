void sub_000000014105A320(void* pEffect, float fScaleA, float fScaleB, int nKind, int nCount, void* pTarget, void* pExtra, float fWeight, bool bBlend);   // 0x000000014105A320
void sub_000000014105A670(void* pEffect, float fScaleA, float fScaleB, int nKind, int nCount, void* pTarget, void* pExtra, float fWeight, bool bBlend);   // 0x000000014105A670
void sub_000000014105AA00(void* pEffect, float fScaleA, float fScaleB, int nKind, int nCount, void* pTarget, void* pExtra, float fWeight, bool bBlend);   // 0x000000014105AA00
void sub_000000014105AE80(void* pEffect, float fScaleA, float fScaleB, int nKind, int nCount, void* pTarget, void* pExtra, float fWeight, bool bBlend);   // 0x000000014105AE80

// Weighs two spheres by their surface area and forwards to the kind's blended or plain routine.
// 0x0000000141056C10
void sub_0000000141056C10(void* pEffect, void* pTarget, int nCount, int nKind, float fRadiusA, float fRadiusB, bool bSingle)
{
    if (fRadiusB > 0.0f && !bSingle)
    {
        const float fAreaA = 12.566371f * fRadiusA * fRadiusA;
        const float fAreaB = 12.566371f * fRadiusB * fRadiusB;
        const float fWeight = fAreaB / (fAreaA + fAreaB);
        if (nKind == 12)
            sub_000000014105A320(pEffect, fRadiusA, fRadiusB, nKind, nCount, pTarget, nullptr, fWeight, true);
        else
            sub_000000014105A670(pEffect, fRadiusA, fRadiusB, nKind, nCount, pTarget, nullptr, fWeight, true);
    }
    else
    {
        if (nKind == 12)
            sub_000000014105AA00(pEffect, 1.0f, 0.0f, nKind, nCount, pTarget, nullptr, 0.0f, false);
        else
            sub_000000014105AE80(pEffect, 1.0f, 0.0f, nKind, nCount, pTarget, nullptr, 0.0f, false);
    }
}

void sub_0000000140FD6050(void* pEffect, float fScaleA, float fScaleB, int nKind, int nCount, void* pTarget, void* pExtra, float fWeight, bool bBlend);   // 0x0000000140FD6050
void sub_0000000140FD63A0(void* pEffect, float fScaleA, float fScaleB, int nKind, int nCount, void* pTarget, void* pExtra, float fWeight, bool bBlend);   // 0x0000000140FD63A0
void sub_0000000140FD6730(void* pEffect, float fScaleA, float fScaleB, int nKind, int nCount, void* pTarget, void* pExtra, float fWeight, bool bBlend);   // 0x0000000140FD6730
void sub_0000000140FD6BB0(void* pEffect, float fScaleA, float fScaleB, int nKind, int nCount, void* pTarget, void* pExtra, float fWeight, bool bBlend);   // 0x0000000140FD6BB0

// Weighs two spheres by their surface area and forwards to the kind's blended or plain routine.
// 0x0000000140FD2940
void sub_0000000140FD2940(void* pEffect, void* pTarget, int nCount, int nKind, float fRadiusA, float fRadiusB, bool bSingle)
{
    if (fRadiusB > 0.0f && !bSingle)
    {
        const float fAreaA = 12.566371f * fRadiusA * fRadiusA;
        const float fAreaB = 12.566371f * fRadiusB * fRadiusB;
        const float fWeight = fAreaB / (fAreaA + fAreaB);
        if (nKind == 12)
            sub_0000000140FD6050(pEffect, fRadiusA, fRadiusB, nKind, nCount, pTarget, nullptr, fWeight, true);
        else
            sub_0000000140FD63A0(pEffect, fRadiusA, fRadiusB, nKind, nCount, pTarget, nullptr, fWeight, true);
    }
    else
    {
        if (nKind == 12)
            sub_0000000140FD6730(pEffect, 1.0f, 0.0f, nKind, nCount, pTarget, nullptr, 0.0f, false);
        else
            sub_0000000140FD6BB0(pEffect, 1.0f, 0.0f, nKind, nCount, pTarget, nullptr, 0.0f, false);
    }
}

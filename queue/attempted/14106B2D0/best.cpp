// iblis: fp:fast
// Processes the two planes of a source with the context's scale: the first by one of six routines picked by the
// context's third factor (none, equal to the first, or another) and the plane format (12 or not), the second by
// the plain pair with both flags set. Always succeeds.

struct Plane_14106B2D0
{
    void* pData;                            // 0x00
    int nCount;                             // 0x08
    int nFormat;                            // 0x0C
};
struct Source_14106B2D0
{
    void* p00;                              // 0x00
    Plane_14106B2D0 tFirst;                 // 0x08
    Plane_14106B2D0 tSecond;                // 0x18
};
struct Context_14106B2D0
{
    char p00[0x60];
    float fScaleX;                          // 0x60
    float fScaleY;                          // 0x64
    float fScaleZ;                          // 0x68
};
struct Target_14106B2D0;

typedef void Fn_14106B2D0(void* pData, float fX, float fY, float fZ, int nFormat, int nCount, void* pExtra, Target_14106B2D0* pTarget, bool bFirst, bool bSecond);
Fn_14106B2D0 sub_000000014106D920;   // 0x000000014106D920
Fn_14106B2D0 sub_000000014106DF20;   // 0x000000014106DF20
Fn_14106B2D0 sub_000000014106FF00;   // 0x000000014106FF00
Fn_14106B2D0 sub_00000001410706F0;   // 0x00000001410706F0
Fn_14106B2D0 sub_0000000141070F10;   // 0x0000000141070F10
Fn_14106B2D0 sub_00000001410715D0;   // 0x00000001410715D0

// 0x000000014106B2D0
bool sub_000000014106B2D0(Context_14106B2D0* pContext, Source_14106B2D0* pSource, Target_14106B2D0* pTarget)
{
    const float fZ = pContext->fScaleZ;
    const float fX = pContext->fScaleX;
    const float fY = pContext->fScaleY;
    const Plane_14106B2D0 tFirst = pSource->tFirst;
    const Plane_14106B2D0 tSecond = pSource->tSecond;

    if (tFirst.nCount)
    {
        if (fZ > 0.0f)
        {
            if (fZ == fX)
            {
                if (tFirst.nFormat == 12)
                    sub_000000014106D920(tFirst.pData, fX, fY, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pTarget, false, false);
                else
                    sub_000000014106DF20(tFirst.pData, fX, fY, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pTarget, false, false);
            }
            else
            {
                if (tFirst.nFormat == 12)
                    sub_000000014106FF00(tFirst.pData, fX, fY, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pTarget, false, false);
                else
                    sub_00000001410706F0(tFirst.pData, fX, fY, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pTarget, false, false);
            }
        }
        else
        {
            if (tFirst.nFormat == 12)
                sub_0000000141070F10(tFirst.pData, fX, fY, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pTarget, false, false);
            else
                sub_00000001410715D0(tFirst.pData, fX, fY, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pTarget, false, false);
        }
    }

    if (tSecond.nCount)
    {
        if (tSecond.nFormat == 12)
            sub_000000014106D920(tSecond.pData, fX, fY, 0.0f, tSecond.nFormat, tSecond.nCount, nullptr, pTarget, true, true);
        else
            sub_000000014106DF20(tSecond.pData, fX, fY, 0.0f, tSecond.nFormat, tSecond.nCount, nullptr, pTarget, true, true);
    }
    return true;
}

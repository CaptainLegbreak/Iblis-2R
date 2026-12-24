// iblis: fp:fast
// Processes the two planes of a source with the context's scale: the first by one of six routines picked by the
// context's third factor (none, equal to the first, or another) and the plane format (12 or not), the second by
// the plain pair with both flags set. Always succeeds.

struct Plane_140FE7000
{
    void* pData;                            // 0x00
    int nCount;                             // 0x08
    int nFormat;                            // 0x0C
};
struct Source_140FE7000
{
    void* p00;                              // 0x00
    Plane_140FE7000 tFirst;                 // 0x08
    Plane_140FE7000 tSecond;                // 0x18
};
struct Context_140FE7000
{
    char p00[0x60];
    float fScaleX;                          // 0x60
    float fScaleY;                          // 0x64
    float fScaleZ;                          // 0x68
};
struct Target_140FE7000;

typedef void Fn_140FE7000(void* pData, float fX, float fY, float fZ, int nFormat, int nCount, void* pExtra, Target_140FE7000* pTarget, bool bFirst, bool bSecond);
Fn_140FE7000 sub_0000000140FE9650;   // 0x0000000140FE9650
Fn_140FE7000 sub_0000000140FE9C50;   // 0x0000000140FE9C50
Fn_140FE7000 sub_0000000140FEBC30;   // 0x0000000140FEBC30
Fn_140FE7000 sub_0000000140FEC420;   // 0x0000000140FEC420
Fn_140FE7000 sub_0000000140FECC40;   // 0x0000000140FECC40
Fn_140FE7000 sub_0000000140FED300;   // 0x0000000140FED300

// 0x0000000140FE7000
bool sub_0000000140FE7000(Context_140FE7000* pContext, Source_140FE7000* pSource, Target_140FE7000* pTarget)
{
    const float fZ = pContext->fScaleZ;
    const float fX = pContext->fScaleX;
    const float fY = pContext->fScaleY;
    const Plane_140FE7000 tFirst = pSource->tFirst;
    const Plane_140FE7000 tSecond = pSource->tSecond;

    if (tFirst.nCount)
    {
        if (fZ > 0.0f)
        {
            if (fZ == fX)
            {
                if (tFirst.nFormat == 12)
                    sub_0000000140FE9650(tFirst.pData, fX, fY, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pTarget, false, false);
                else
                    sub_0000000140FE9C50(tFirst.pData, fX, fY, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pTarget, false, false);
            }
            else
            {
                if (tFirst.nFormat == 12)
                    sub_0000000140FEBC30(tFirst.pData, fX, fY, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pTarget, false, false);
                else
                    sub_0000000140FEC420(tFirst.pData, fX, fY, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pTarget, false, false);
            }
        }
        else
        {
            if (tFirst.nFormat == 12)
                sub_0000000140FECC40(tFirst.pData, fX, fY, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pTarget, false, false);
            else
                sub_0000000140FED300(tFirst.pData, fX, fY, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pTarget, false, false);
        }
    }

    if (tSecond.nCount)
    {
        if (tSecond.nFormat == 12)
            sub_0000000140FE9650(tSecond.pData, fX, fY, 0.0f, tSecond.nFormat, tSecond.nCount, nullptr, pTarget, true, true);
        else
            sub_0000000140FE9C50(tSecond.pData, fX, fY, 0.0f, tSecond.nFormat, tSecond.nCount, nullptr, pTarget, true, true);
    }
    return true;
}

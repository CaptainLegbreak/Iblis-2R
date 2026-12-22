// Copies a sound's custom rolloff curve (distance and gain of each point) into the output array; logs and returns
// false when the reference is empty.
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
struct RolloffPoint_140D5DCB0
{
    float fDistance;                        // 0x00
    float fGain;                            // 0x04
    float fCurve;                           // 0x08
};
struct RolloffCurve_140D5DCB0
{
    RolloffPoint_140D5DCB0* pPoints;        // 0x00
    unsigned long long nPoints;             // 0x08
};
struct Point_140D5DCB0
{
    float fDistance;
    float fGain;
};
struct PointArray_140D5DCB0
{
    Point_140D5DCB0* pData;
};
void sub_0000000140D5EA20(PointArray_140D5DCB0* pArray, unsigned long long nCount);   // 0x0000000140D5EA20
struct Reference_140D5DCB0
{
    RolloffCurve_140D5DCB0** ppCurve;
};
// 0x0000000140D5DCB0
bool sub_0000000140D5DCB0(void* pThis, const Reference_140D5DCB0* pReference, PointArray_140D5DCB0* pOut)
{
    (void)pThis;
    if (pReference->ppCurve)
    {
        RolloffCurve_140D5DCB0* pCurve = *pReference->ppCurve;
        if (pCurve)
        {
            sub_0000000140D5EA20(pOut, pCurve->nPoints);
            unsigned long long i = 0;
            if (i < pCurve->nPoints)
            {
                const RolloffPoint_140D5DCB0* pPoint = pCurve->pPoints;
                do
                {
                    Point_140D5DCB0& tPoint = pOut->pData[i];
                    tPoint.fDistance = pPoint->fDistance;
                    tPoint.fGain = pPoint->fGain;
                    ++pPoint;
                } while (++i < pCurve->nPoints);
            }
            return true;
        }
    }
    sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "Attempted to get custom rolloff points from a empty/null reference");
    return false;
}

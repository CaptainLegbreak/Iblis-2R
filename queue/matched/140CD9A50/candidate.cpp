// Copies a sound's custom rolloff curve (distance and gain of each point) into the output array; logs and returns
// false when the reference is empty.
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct RolloffPoint_140CD9A50
{
    float fDistance;                        // 0x00
    float fGain;                            // 0x04
    float fCurve;                           // 0x08
};
struct RolloffCurve_140CD9A50
{
    RolloffPoint_140CD9A50* pPoints;        // 0x00
    unsigned long long nPoints;             // 0x08
};
struct Point_140CD9A50
{
    float fDistance;
    float fGain;
};
struct Vector_140CDA7C0
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140CDA7C0
    Point_140CD9A50* pData;
};
struct Reference_140CD9A50
{
    RolloffCurve_140CD9A50** ppCurve;
};
// 0x0000000140CD9A50
bool sub_0000000140CD9A50(void* pThis, const Reference_140CD9A50* pReference, Vector_140CDA7C0* pOut)
{
    (void)pThis;
    if (pReference->ppCurve)
    {
        RolloffCurve_140CD9A50* pCurve = *pReference->ppCurve;
        if (pCurve)
        {
            pOut->Resize(pCurve->nPoints);
            unsigned long long i = 0;
            if (i < pCurve->nPoints)
            {
                const RolloffPoint_140CD9A50* pPoint = pCurve->pPoints;
                do
                {
                    Point_140CD9A50& tPoint = pOut->pData[i];
                    tPoint.fDistance = pPoint->fDistance;
                    tPoint.fGain = pPoint->fGain;
                    ++pPoint;
                } while (++i < pCurve->nPoints);
            }
            return true;
        }
    }
    sub_0000000140B57020("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "Attempted to get custom rolloff points from a empty/null reference");
    return false;
}

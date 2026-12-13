struct Measure_140F82650;

struct MeasureOps_140F82650
{
    void* pfnSlot0;
    void* pfnSlot1;
    void* pfnSlot2;
    float (*pfnGetLeading)(Measure_140F82650* pMeasure, bool bScaled);
    float (*pfnGetTrailing)(Measure_140F82650* pMeasure, bool bScaled);
};

struct Measure_140F82650
{
    MeasureOps_140F82650* pOps;
};

// 0x0000000140F82650
float sub_0000000140F82650(Measure_140F82650* pMeasure, bool bScaled)
{
    MeasureOps_140F82650* pOps = pMeasure->pOps;
    float fLeading = pOps->pfnGetLeading(pMeasure, bScaled);
    return pOps->pfnGetTrailing(pMeasure, bScaled) + fLeading;
}

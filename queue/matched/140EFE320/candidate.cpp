struct Measure_140EFE320;

struct MeasureOps_140EFE320
{
    void* pfnSlot0;
    void* pfnSlot1;
    void* pfnSlot2;
    float (*pfnGetLeading)(Measure_140EFE320* pMeasure, bool bScaled);
    float (*pfnGetTrailing)(Measure_140EFE320* pMeasure, bool bScaled);
};

struct Measure_140EFE320
{
    MeasureOps_140EFE320* pOps;
};

// 0x0000000140EFE320
float sub_0000000140EFE320(Measure_140EFE320* pMeasure, bool bScaled)
{
    MeasureOps_140EFE320* pOps = pMeasure->pOps;
    float fLeading = pOps->pfnGetLeading(pMeasure, bScaled);
    return pOps->pfnGetTrailing(pMeasure, bScaled) + fLeading;
}

struct Self_1406F17B0 { void* pSource; void* p8; void* pValue; };
struct Capture_1406F17B0 { Self_1406F17B0* pSelf; void** ppValue; };
struct Pool_1401B1320;
struct Registry_1401B1320
{
    Pool_1401B1320& Assure();   // 0x00000001401B1320
};
void sub_00000001406FA800(void** ppRange, Capture_1406F17B0* pCapture);   // 0x00000001406FA800
// 0x00000001406F17B0
void sub_00000001406F17B0(Self_1406F17B0* pSelf)
{
    void* pValue = pSelf->pValue;
    void* pRange = (&((Registry_1401B1320*)(pSelf->pSource))->Assure());
    Capture_1406F17B0 tCapture = { pSelf, &pValue };
    sub_00000001406FA800(&pRange, &tCapture);
}

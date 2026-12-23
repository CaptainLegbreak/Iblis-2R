struct Self_1406F28A0 { void* pSource; void* p8; void* pValue; };
struct Capture_1406F28A0 { Self_1406F28A0* pSelf; void** ppValue; };
struct Pool_1401B15C0;
struct Registry_1401B15C0
{
    Pool_1401B15C0& Assure();   // 0x00000001401B15C0
};
void sub_00000001406FAB90(void** ppRange, Capture_1406F28A0* pCapture);   // 0x00000001406FAB90
// 0x00000001406F28A0
void sub_00000001406F28A0(Self_1406F28A0* pSelf)
{
    void* pValue = pSelf->pValue;
    void* pRange = (&((Registry_1401B15C0*)(pSelf->pSource))->Assure());
    Capture_1406F28A0 tCapture = { pSelf, &pValue };
    sub_00000001406FAB90(&pRange, &tCapture);
}

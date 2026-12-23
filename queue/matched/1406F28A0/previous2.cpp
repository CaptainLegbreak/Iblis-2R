struct Self_1406F28A0 { void* pSource; void* p8; void* pValue; };
struct Capture_1406F28A0 { Self_1406F28A0* pSelf; void** ppValue; };
void* Assure(void* pSource);   // 0x00000001401B15C0
void sub_00000001406FAB90(void** ppRange, Capture_1406F28A0* pCapture);   // 0x00000001406FAB90
// 0x00000001406F28A0
void sub_00000001406F28A0(Self_1406F28A0* pSelf)
{
    void* pValue = pSelf->pValue;
    void* pRange = Assure(pSelf->pSource);
    Capture_1406F28A0 tCapture = { pSelf, &pValue };
    sub_00000001406FAB90(&pRange, &tCapture);
}

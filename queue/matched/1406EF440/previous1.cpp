struct Self_1406EF440 { void* pSource; void* p8; void* pValue; };
struct Capture_1406EF440 { Self_1406EF440* pSelf; void** ppValue; };
void* sub_0000000140596720(void* pSource);   // 0x0000000140596720
void sub_00000001406FA240(void** ppRange, Capture_1406EF440* pCapture);   // 0x00000001406FA240
// 0x00000001406EF440
void sub_00000001406EF440(Self_1406EF440* pSelf)
{
    void* pValue = pSelf->pValue;
    void* pRange = sub_0000000140596720(pSelf->pSource);
    Capture_1406EF440 tCapture = { pSelf, &pValue };
    sub_00000001406FA240(&pRange, &tCapture);
}

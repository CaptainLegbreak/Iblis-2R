struct Self_1406EF440 { void* pSource; void* p8; void* pValue; };
struct Capture_1406EF440 { Self_1406EF440* pSelf; void** ppValue; };
struct Pool_140596720;
struct Registry_140596720
{
    Pool_140596720& Assure();   // 0x0000000140596720
};
void sub_00000001406FA240(void** ppRange, Capture_1406EF440* pCapture);   // 0x00000001406FA240
// 0x00000001406EF440
void sub_00000001406EF440(Self_1406EF440* pSelf)
{
    void* pValue = pSelf->pValue;
    void* pRange = (&((Registry_140596720*)(pSelf->pSource))->Assure());
    Capture_1406EF440 tCapture = { pSelf, &pValue };
    sub_00000001406FA240(&pRange, &tCapture);
}

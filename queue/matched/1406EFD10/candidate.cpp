struct Self_1406EFD10 { void* pSource; void* p8; void* pValue; };
struct Capture_1406EFD10 { Self_1406EFD10* pSelf; void** ppValue; };
struct Pool_14058D580;
struct Registry_14058D580
{
    Pool_14058D580& Assure();   // 0x000000014058D580
};
void sub_00000001406FA5B0(void** ppRange, Capture_1406EFD10* pCapture);   // 0x00000001406FA5B0
// 0x00000001406EFD10
void sub_00000001406EFD10(Self_1406EFD10* pSelf)
{
    void* pValue = pSelf->pValue;
    void* pRange = (&((Registry_14058D580*)(pSelf->pSource))->Assure());
    Capture_1406EFD10 tCapture = { pSelf, &pValue };
    sub_00000001406FA5B0(&pRange, &tCapture);
}

struct Self_140681B80 { void* pSource; void* p8; void* pValue; };
struct Capture_140681B80 { Self_140681B80* pSelf; void** ppValue; };
struct Pool_1401739D0;
struct Registry_1401739D0
{
    Pool_1401739D0& Assure();   // 0x00000001401739D0
};
void sub_000000014068ABD0(void** ppRange, Capture_140681B80* pCapture);   // 0x000000014068ABD0
// 0x0000000140681B80
void sub_0000000140681B80(Self_140681B80* pSelf)
{
    void* pValue = pSelf->pValue;
    void* pRange = (&((Registry_1401739D0*)(pSelf->pSource))->Assure());
    Capture_140681B80 tCapture = { pSelf, &pValue };
    sub_000000014068ABD0(&pRange, &tCapture);
}

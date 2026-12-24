struct Self_140682C70 { void* pSource; void* p8; void* pValue; };
struct Capture_140682C70 { Self_140682C70* pSelf; void** ppValue; };
struct Pool_140173C70;
struct Registry_140173C70
{
    Pool_140173C70& Assure();   // 0x0000000140173C70
};
void sub_000000014068AF60(void** ppRange, Capture_140682C70* pCapture);   // 0x000000014068AF60
// 0x0000000140682C70
void sub_0000000140682C70(Self_140682C70* pSelf)
{
    void* pValue = pSelf->pValue;
    void* pRange = (&((Registry_140173C70*)(pSelf->pSource))->Assure());
    Capture_140682C70 tCapture = { pSelf, &pValue };
    sub_000000014068AF60(&pRange, &tCapture);
}

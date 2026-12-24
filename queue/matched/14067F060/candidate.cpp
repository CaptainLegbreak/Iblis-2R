struct Self_14067F060 { void* pSource; void* p8; void* pValue; };
struct Capture_14067F060 { Self_14067F060* pSelf; void** ppValue; };
struct Pool_140527590;
struct Registry_140527590
{
    Pool_140527590& Assure();   // 0x0000000140527590
};
void sub_000000014068A2F0(void** ppRange, Capture_14067F060* pCapture);   // 0x000000014068A2F0
// 0x000000014067F060
void sub_000000014067F060(Self_14067F060* pSelf)
{
    void* pValue = pSelf->pValue;
    void* pRange = (&((Registry_140527590*)(pSelf->pSource))->Assure());
    Capture_14067F060 tCapture = { pSelf, &pValue };
    sub_000000014068A2F0(&pRange, &tCapture);
}

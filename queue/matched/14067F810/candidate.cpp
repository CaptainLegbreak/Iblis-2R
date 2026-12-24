struct Self_14067F810 { void* pSource; void* p8; void* pValue; };
struct Capture_14067F810 { Self_14067F810* pSelf; void** ppValue; };
struct Pool_140527DF0;
struct Registry_140527DF0
{
    Pool_140527DF0& Assure();   // 0x0000000140527DF0
};
void sub_000000014068A610(void** ppRange, Capture_14067F810* pCapture);   // 0x000000014068A610
// 0x000000014067F810
void sub_000000014067F810(Self_14067F810* pSelf)
{
    void* pValue = pSelf->pValue;
    void* pRange = (&((Registry_140527DF0*)(pSelf->pSource))->Assure());
    Capture_14067F810 tCapture = { pSelf, &pValue };
    sub_000000014068A610(&pRange, &tCapture);
}

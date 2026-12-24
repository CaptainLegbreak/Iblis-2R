struct Self_1406800E0 { void* pSource; void* p8; void* pValue; };
struct Capture_1406800E0 { Self_1406800E0* pSelf; void** ppValue; };
struct Pool_14051EBB0;
struct Registry_14051EBB0
{
    Pool_14051EBB0& Assure();   // 0x000000014051EBB0
};
void sub_000000014068A980(void** ppRange, Capture_1406800E0* pCapture);   // 0x000000014068A980
// 0x00000001406800E0
void sub_00000001406800E0(Self_1406800E0* pSelf)
{
    void* pValue = pSelf->pValue;
    void* pRange = (&((Registry_14051EBB0*)(pSelf->pSource))->Assure());
    Capture_1406800E0 tCapture = { pSelf, &pValue };
    sub_000000014068A980(&pRange, &tCapture);
}

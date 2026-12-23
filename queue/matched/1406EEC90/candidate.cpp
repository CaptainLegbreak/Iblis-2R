struct Self_1406EEC90 { void* pSource; void* p8; void* pValue; };
struct Capture_1406EEC90 { Self_1406EEC90* pSelf; void** ppValue; };
struct Pool_140595EC0;
struct Registry_140595EC0
{
    Pool_140595EC0& Assure();   // 0x0000000140595EC0
};
void sub_00000001406F9F20(void** ppRange, Capture_1406EEC90* pCapture);   // 0x00000001406F9F20
// 0x00000001406EEC90
void sub_00000001406EEC90(Self_1406EEC90* pSelf)
{
    void* pValue = pSelf->pValue;
    void* pRange = (&((Registry_140595EC0*)(pSelf->pSource))->Assure());
    Capture_1406EEC90 tCapture = { pSelf, &pValue };
    sub_00000001406F9F20(&pRange, &tCapture);
}

struct sub_000000014070BF60_Obj { void* pFirst; char pad[8]; void* pValue; };
struct sub_000000014070BF60_Capture { sub_000000014070BF60_Obj* pThis; void** ppValue; sub_000000014070BF60_Obj*** pppThis; };
struct Registry_1406F8C80
{
    void* Assure();   // 0x00000001406F8C80
};
void sub_000000014070F240(void** ppResult, sub_000000014070BF60_Capture* pCapture);   // 0x000000014070F240

// 0x000000014070BF60
void sub_000000014070BF60(sub_000000014070BF60_Obj* pThis)
{
    sub_000000014070BF60_Obj* pSelf = pThis;
    sub_000000014070BF60_Obj** ppThis = &pThis;
    // non-original: a lambda around the rest; its copies give the values the original's registers
    [&, pThis]() mutable
    {
        void* pValue = pThis->pValue;
        void* pFirst = pThis->pFirst;
        void* pResult = ((Registry_1406F8C80*)pFirst)->Assure();
        sub_000000014070BF60_Capture capture = { pSelf, &pValue, &ppThis };
        sub_000000014070F240(&pResult, &capture);
    }();
}

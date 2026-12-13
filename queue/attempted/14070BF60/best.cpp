struct sub_000000014070BF60_Obj { void* pFirst; char pad[8]; void* pValue; };
struct sub_000000014070BF60_Capture { sub_000000014070BF60_Obj* pThis; void** ppValue; sub_000000014070BF60_Obj*** pppThis; };
void* sub_00000001406F8C80(void* p);   // 0x00000001406F8C80
void sub_000000014070F240(void** ppResult, sub_000000014070BF60_Capture* pCapture);   // 0x000000014070F240

// 0x000000014070BF60
void sub_000000014070BF60(sub_000000014070BF60_Obj* pThis)
{
    sub_000000014070BF60_Obj* pSelf = pThis;
    sub_000000014070BF60_Obj** ppThis = &pThis;
    void* pValue = pThis->pValue;
    void* pFirst = pThis->pFirst;
    void* pResult = sub_00000001406F8C80(pFirst);
    sub_000000014070BF60_Capture capture = { pSelf, &pValue, &ppThis };
    sub_000000014070F240(&pResult, &capture);
}

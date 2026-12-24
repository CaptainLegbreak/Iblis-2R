struct sub_000000014069C290_Obj { void* pFirst; char pad[8]; void* pValue; };
struct sub_000000014069C290_Capture { sub_000000014069C290_Obj* pThis; void** ppValue; sub_000000014069C290_Obj*** pppThis; };
struct Registry_140689050
{
    void* Assure();   // 0x0000000140689050
};
void sub_000000014069F540(void** ppResult, sub_000000014069C290_Capture* pCapture);   // 0x000000014069F540

// 0x000000014069C290
void sub_000000014069C290(sub_000000014069C290_Obj* pThis)
{
    sub_000000014069C290_Obj* pSelf = pThis;
    sub_000000014069C290_Obj** ppThis = &pThis;
    // non-original: a lambda around the rest; its copies give the values the original's registers
    [&, pThis]() mutable
    {
        void* pValue = pThis->pValue;
        void* pFirst = pThis->pFirst;
        void* pResult = ((Registry_140689050*)pFirst)->Assure();
        sub_000000014069C290_Capture capture = { pSelf, &pValue, &ppThis };
        sub_000000014069F540(&pResult, &capture);
    }();
}

struct sub_000000014082B0D0_Self
{
    void* pSource;
    void* p8;
    void* pContext;
};

struct sub_000000014082B0D0_Closure
{
    sub_000000014082B0D0_Self* pSelf;
    void** ppContext;
    sub_000000014082B0D0_Self** ppSelf;
};

struct Pool_1406F8E90;
struct Registry_1406F8E90
{
    Pool_1406F8E90& Assure();   // 0x00000001406F8E90
};
void sub_0000000140836AF0(void** ppIter, sub_000000014082B0D0_Closure* pClosure); // 0x0000000140836AF0

// 0x000000014082B0D0
void sub_000000014082B0D0(sub_000000014082B0D0_Self* pThis)
{
    void* pContext = pThis->pContext;
    sub_000000014082B0D0_Self* pOwner = pThis;
    void* pIter = (&((Registry_1406F8E90*)(pThis->pSource))->Assure());
    sub_000000014082B0D0_Closure closure = { pThis, &pContext, &pOwner };
    sub_0000000140836AF0(&pIter, &closure);
}

struct sub_00000001408916A0_Self
{
    void* pSource;
    void* p8;
    void* pContext;
};

struct sub_00000001408916A0_Closure
{
    sub_00000001408916A0_Self* pSelf;
    void** ppContext;
    bool* pDone;
};

struct Pool_140849620;
struct Registry_140849620
{
    Pool_140849620& Assure();   // 0x0000000140849620
};
void sub_0000000140897D10(void** ppIter, sub_00000001408916A0_Closure* pClosure); // 0x0000000140897D10

// 0x00000001408916A0
void sub_00000001408916A0(sub_00000001408916A0_Self* pThis)
{
    void* pContext = pThis->pContext;
    bool bDone = false;
    void* pIter = (&((Registry_140849620*)(pThis->pSource))->Assure());
    sub_00000001408916A0_Closure closure = { pThis, &pContext, &bDone };
    sub_0000000140897D10(&pIter, &closure);
}

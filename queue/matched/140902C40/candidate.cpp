struct sub_0000000140902C40_Self
{
    void* pSource;
    void* p8;
    void* pContext;
};

struct sub_0000000140902C40_Closure
{
    sub_0000000140902C40_Self* pSelf;
    void** ppContext;
    bool* pDone;
};

void* sub_00000001408BAB20(void* pSource); // 0x00000001408BAB20
void sub_0000000140909330(void** ppIter, sub_0000000140902C40_Closure* pClosure); // 0x0000000140909330

// 0x0000000140902C40
void sub_0000000140902C40(sub_0000000140902C40_Self* pThis)
{
    void* pContext = pThis->pContext;
    bool bDone = false;
    void* pIter = sub_00000001408BAB20(pThis->pSource);
    sub_0000000140902C40_Closure closure = { pThis, &pContext, &bDone };
    sub_0000000140909330(&pIter, &closure);
}

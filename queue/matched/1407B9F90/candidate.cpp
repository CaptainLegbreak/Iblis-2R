struct sub_00000001407B9F90_Self
{
    void* pSource;
    void* p8;
    void* pContext;
};

struct sub_00000001407B9F90_Closure
{
    sub_00000001407B9F90_Self* pSelf;
    void** ppContext;
    sub_00000001407B9F90_Self** ppSelf;
};

struct Pool_140689260;
struct Registry_140689260
{
    Pool_140689260& Assure();   // 0x0000000140689260
};
void sub_00000001407C5930(void** ppIter, sub_00000001407B9F90_Closure* pClosure); // 0x00000001407C5930

// 0x00000001407B9F90
void sub_00000001407B9F90(sub_00000001407B9F90_Self* pThis)
{
    void* pContext = pThis->pContext;
    sub_00000001407B9F90_Self* pOwner = pThis;
    void* pIter = (&((Registry_140689260*)(pThis->pSource))->Assure());
    sub_00000001407B9F90_Closure closure = { pThis, &pContext, &pOwner };
    sub_00000001407C5930(&pIter, &closure);
}

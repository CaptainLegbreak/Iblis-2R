int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40

struct sub_0000000140D11620_Child
{
    char aUnk00[0xC];
    int nCurrent;   // 0x0C
    char aUnk10[0x20];
    int nTarget;    // 0x30
};

struct sub_0000000140D11620_Object;

struct sub_0000000140D11620_Vtbl
{
    void* apUnk00[4];
    void (*pfnApply)(sub_0000000140D11620_Object* pThis, void* pArg, int nValue);   // +0x20
};

struct sub_0000000140D11620_Object
{
    sub_0000000140D11620_Vtbl* pVtbl;      // 0x00
    sub_0000000140D11620_Child* pChild;    // 0x08
    sub_0000000140D11620_Child* pTarget;   // 0x10
};

// 0x0000000140D11620
void sub_0000000140D11620(sub_0000000140D11620_Object* pObject, void* pArg)
{
    if (pObject->pTarget)
    {
        pObject->pTarget->nCurrent = pObject->pTarget->nTarget;
        void (*pfnApply)(sub_0000000140D11620_Object*, void*, int) = pObject->pVtbl->pfnApply;
        pfnApply(pObject, pArg, sub_0000000140823E40(pObject->pTarget));
    }
}

typedef void(__fastcall* CallbackFn)(void*, void*, int, void*);

struct D2UnknownStrc
{
    void* p0;                               // 0x00
    CallbackFn pfnCallback;                 // 0x08
    char unk0x010[0x18 - 0x10];
    char data18[0x78 - 0x18];               // 0x18
    void* pContext;                         // 0x78
};

// 0x000000014113B0C0
void sub_000000014113B0C0(D2UnknownStrc* pThis, int* pValue, void* pArg)
{
    pThis->pfnCallback(pThis->pContext, pThis->data18, *pValue, pArg);
}

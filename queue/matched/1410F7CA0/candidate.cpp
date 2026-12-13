struct D2UnknownStrc;
typedef void(__fastcall* CallbackFn)(void*, void*, void*, unsigned char);

struct D2UnknownStrc
{
    void* p0;                               // 0x00
    CallbackFn pfnCallback;                 // 0x08
    unsigned char nFlag;                    // 0x10
    char unk0x011[0x18 - 0x11];
    char data18[0x40 - 0x18];               // 0x18
    char data40[0x68 - 0x40];               // 0x40
    void* pContext;                         // 0x68
};

// 0x00000001410F7CA0
void sub_00000001410F7CA0(D2UnknownStrc* pThis)
{
    pThis->pfnCallback(pThis->pContext, pThis->data40, pThis->data18, pThis->nFlag);
}

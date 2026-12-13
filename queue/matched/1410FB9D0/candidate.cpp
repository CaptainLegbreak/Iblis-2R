typedef void (*sub_00000001410FB9D0Fn)(void* pContext, void* pArg1, void* pArg2, void* pState, void* pData);

struct sub_00000001410FB9D0Strc
{
    void* pUnk0;
    sub_00000001410FB9D0Fn pfnCallback;
    char data10[0x28];
    char state38[0x80 - 0x38];
    void* pContext;
};

// 0x00000001410FB9D0
void sub_00000001410FB9D0(sub_00000001410FB9D0Strc* p, void* pArg1, void* pArg2)
{
    p->pfnCallback(p->pContext, pArg1, pArg2, p->state38, p->data10);
}

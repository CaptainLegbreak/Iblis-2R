typedef void (*sub_0000000141103400Fn)(void* pContext, void* pArg1, void* pArg2, void* pState, void* pData);

struct sub_000000014107F040Strc
{
    void* pUnk0;
    sub_0000000141103400Fn pfnCallback;
    char data10[0x28];
    char state38[0x90 - 0x38];
    void* pContext;
};

// 0x000000014107F040
void sub_000000014107F040(sub_000000014107F040Strc* p, void* pArg1, void* pArg2)
{
    p->pfnCallback(p->pContext, pArg1, pArg2, p->state38, p->data10);
}

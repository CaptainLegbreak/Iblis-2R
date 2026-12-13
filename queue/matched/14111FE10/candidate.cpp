// Calls the stored function with the stored context and the addresses of six stored members.
struct Call_000000014111FE10
{
    void* pUnk0x00;
    void (*pfnCall)(void*, void*, void*, void*, void*, void*, void*);   // 0x08
    char tArg5[0x28];                    // 0x10
    char tArg4[0x18];                    // 0x38
    char tArg3[0x28];                    // 0x50
    char tArg2[0x28];                    // 0x78
    char tArg1[0x20];                    // 0xA0
    char tArg0[0x28];                    // 0xC0
    void* pContext;                      // 0xE8
};

// 0x000000014111FE10
void sub_000000014111FE10(Call_000000014111FE10* pThis)
{
    pThis->pfnCall(pThis->pContext, pThis->tArg0, pThis->tArg1, pThis->tArg2, pThis->tArg3, pThis->tArg4, pThis->tArg5);
}

struct D2Call140BCD680Strc
{
    void* p0;                           // 0x00
    unsigned int n8;                    // 0x08
    unsigned int nC;                    // 0x0C
    char pad0x10[0x18 - 0x10];
    void* p18;                          // 0x18
    void* p20;                          // 0x20
};

typedef int (*D2Fn140BCD680)(void* p18, void* p20, void* pArg, void* p0, unsigned int n8, unsigned int* pC);
extern D2Fn140BCD680 g_0000000141F2E7A0;   // 0x0000000141F2E7A0

// Calls a dynamically loaded entry point with the record's fields.
// 0x0000000140BCD680
int sub_0000000140BCD680(D2Call140BCD680Strc* pCall, void** ppArg)
{
    return g_0000000141F2E7A0(pCall->p18, pCall->p20, *ppArg, pCall->p0, pCall->n8, &pCall->nC);
}

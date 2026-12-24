struct D2Call140B53310Strc
{
    void* p0;                           // 0x00
    unsigned int n8;                    // 0x08
    unsigned int nC;                    // 0x0C
    char pad0x10[0x18 - 0x10];
    void* p18;                          // 0x18
    void* p20;                          // 0x20
};

typedef int (*D2Fn140B53310)(void* p18, void* p20, void* pArg, void* p0, unsigned int n8, unsigned int* pC);
extern D2Fn140B53310 g_0000000141E3F538;   // 0x0000000141E3F538

// Calls a dynamically loaded entry point with the record's fields.
// 0x0000000140B53310
int sub_0000000140B53310(D2Call140B53310Strc* pCall, void** ppArg)
{
    return g_0000000141E3F538(pCall->p18, pCall->p20, *ppArg, pCall->p0, pCall->n8, &pCall->nC);
}

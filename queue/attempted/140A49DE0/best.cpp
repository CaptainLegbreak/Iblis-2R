struct Object_140A49DE0
{
    const void* pVtbl;                      // 0x00
    void* pOwner;                           // 0x08
    char aUnknown10[0x12C];
    int nStatus;                            // 0x13C
};

struct Globals_140A49DE0
{
    char aUnknown00[0x5D8];
    void* p5D8;                             // 0x5D8
};

extern const char g_0000000141684908[];   // 0x0000000141684908
extern Globals_140A49DE0* g_0000000141CFBE70;   // 0x0000000141CFBE70
void sub_0000000140A49FD0(Object_140A49DE0* pThis, int* pStatus);   // 0x0000000140A49FD0
void sub_0000000140A4A0C0(Object_140A49DE0* pThis, void* pContext, int* pStatus, void* pOwner);   // 0x0000000140A4A0C0

// 0x0000000140A49DE0
Object_140A49DE0* sub_0000000140A49DE0(Object_140A49DE0* pThis, void* pOwner)
{
    pThis->pVtbl = g_0000000141684908;
    pThis->nStatus = 0;
    sub_0000000140A49FD0(pThis, &pThis->nStatus);
    if (pThis->nStatus > 0)
        return pThis;
    if (!pOwner)
    {
        pThis->nStatus = 1;
        return pThis;
    }
    pThis->pOwner = pOwner;
    sub_0000000140A4A0C0(pThis, g_0000000141CFBE70->p5D8, &pThis->nStatus, pOwner);
    return pThis;
}

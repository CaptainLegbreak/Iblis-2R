struct Object_140AC3B70
{
    const void* pVtbl;                      // 0x00
    void* pOwner;                           // 0x08
    char aUnknown10[0x12C];
    int nStatus;                            // 0x13C
};

struct Globals_140AC3B70
{
    char aUnknown00[0x5D8];
    void* p5D8;                             // 0x5D8
};

extern const char g_0000000141771B28[];   // 0x0000000141771B28
extern Globals_140AC3B70* g_0000000141DEB098;   // 0x0000000141DEB098
void sub_0000000140AC3D60(Object_140AC3B70* pThis, int* pStatus);   // 0x0000000140AC3D60
void sub_0000000140AC3E50(Object_140AC3B70* pThis, void* pContext, int* pStatus, void* pOwner);   // 0x0000000140AC3E50

// 0x0000000140AC3B70
Object_140AC3B70* sub_0000000140AC3B70(Object_140AC3B70* pThis, void* pOwner)
{
    pThis->pVtbl = g_0000000141771B28;
    pThis->nStatus = 0;
    sub_0000000140AC3D60(pThis, &pThis->nStatus);
    if (pThis->nStatus > 0)
        return pThis;
    if (!pOwner)
    {
        pThis->nStatus = 1;
        return pThis;
    }
    pThis->pOwner = pOwner;
    sub_0000000140AC3E50(pThis, g_0000000141DEB098->p5D8, &pThis->nStatus, pOwner);
    return pThis;
}

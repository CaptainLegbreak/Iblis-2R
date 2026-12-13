void sub_0000000140713320(void* pThis);   // 0x0000000140713320
extern void* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417CE428[];   // 0x00000001417CE428

struct Object_1411A45F0
{
    void** volatile pVtbl;
    void* pA;                               // 0x08
    void* pB;                               // 0x10
    void* pDefault;                         // 0x18
    void* pC;                               // 0x20
    void* pD;                               // 0x28
    int nE;                                 // 0x30
    void* pF;                               // 0x38
    void* pG;                               // 0x40
    int nH;                                 // 0x48
    char aUnk4C[0x50 - 0x4C];
    int nI;                                 // 0x50
};

// 0x00000001411A45F0
Object_1411A45F0* sub_00000001411A45F0(Object_1411A45F0* pThis)
{
    pThis->pVtbl = g_00000001417CE428;
    pThis->pA = nullptr;
    pThis->pC = nullptr;
    pThis->pD = nullptr;
    pThis->nE = 0;
    pThis->pF = nullptr;
    pThis->pG = nullptr;
    pThis->nH = 0;
    sub_0000000140713320(pThis);
    pThis->pDefault = g_0000000141DEAF58;
    pThis->pB = nullptr;
    pThis->nI = 0;
    return pThis;
}

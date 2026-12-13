void sub_0000000140713320(void* pThis);   // 0x0000000140713320
extern void* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417CED68[];   // 0x00000001417CED68

struct Object_1411A0670
{
    void** volatile pVtbl;
    void* pA;                               // 0x08
    void* pB;                               // 0x10
    void* pC;                               // 0x18
    void* pDefault;                         // 0x20
    void* pD;                               // 0x28
    void* pE;                               // 0x30
    int nF;                                 // 0x38
    void* pG;                               // 0x40
    int nCount;                             // 0x48
};

inline void Reset(Object_1411A0670* pThis, void* pDefault)
{
    pThis->pB = nullptr;
    pThis->pDefault = pDefault;
    pThis->pC = nullptr;
}

// 0x00000001411A0670
Object_1411A0670* sub_00000001411A0670(Object_1411A0670* pThis)
{
    pThis->pVtbl = g_00000001417CED68;
    pThis->pA = nullptr;
    pThis->pD = nullptr;
    pThis->pE = nullptr;
    pThis->nF = 0;
    sub_0000000140713320(pThis);
    Reset(pThis, g_0000000141DEAF58);
    pThis->nCount = 1;
    pThis->pG = nullptr;
    return pThis;
}

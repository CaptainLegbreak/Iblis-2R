struct Args_140FEF7E0
{
    void* pA;        // 0x00
    char pad08[0x8];
    void* pB;        // 0x10
    char pad18[0x8];
    void* pC;        // 0x20
    char pad28[0x8];
    void* pD;        // 0x30
    char pad38[0x8];
    void* pE;        // 0x40
    char pad48[0x8];
    void* pF;        // 0x50
    char pad58[0x8];
    void* pG;        // 0x60
    char pad68[0x8];
    void* pH;        // 0x70
};

typedef void* (*Handler_140FEF7E0)(void*, void*, void*, void*, void*, void*, void*, void*);

// Calls the handler with the stored arguments unpacked.
// 0x0000000140FEF7E0
void* sub_0000000140FEF7E0(Args_140FEF7E0* pArgs, void* pUnused, Handler_140FEF7E0 pfnHandler)
{
    return pfnHandler(pArgs->pA, pArgs->pB, pArgs->pC, pArgs->pD, pArgs->pE, pArgs->pF, pArgs->pG, pArgs->pH);
}

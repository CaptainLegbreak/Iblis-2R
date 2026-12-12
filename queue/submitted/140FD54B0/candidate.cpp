struct Args_140FD54B0
{
    void* pA;        // 0x00
    char pad08[0x8];
    void* pB;        // 0x10
    char pad18[0x8];
    void* pC;        // 0x20
    char pad28[0x8];
    void* pD;        // 0x30
    char pad38[0x8];
    int nE;          // 0x40
    char pad44[0xC];
    int nF;          // 0x50
    char pad54[0xC];
    void* pG;        // 0x60
    char pad68[0x8];
    void* pH;        // 0x70
};

typedef void* (*Handler_140FD54B0)(void*, void*, void*, void*, int, int, void*, void*);

// Calls the handler with the stored arguments unpacked.
// 0x0000000140FD54B0
void* sub_0000000140FD54B0(Args_140FD54B0* pArgs, void* pUnused, Handler_140FD54B0 pfnHandler)
{
    return pfnHandler(pArgs->pA, pArgs->pB, pArgs->pC, pArgs->pD, pArgs->nE, pArgs->nF, pArgs->pG, pArgs->pH);
}

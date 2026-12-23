#include <new>

extern void* g_0000000141755930[];   // 0x0000000141755930
struct NameRef_0000000140613F70
{
    NameRef_0000000140613F70(const char* szName);   // 0x0000000140613F70
};

struct Backend_1407E7C40
{
    void** volatile pVtbl;
    void* tName;                            // 0x08
    const char* szId;                       // 0x10
    const char* szDescription;              // 0x18
    unsigned long long nVersion;            // 0x20
    void* pA;                               // 0x28
    void* pB;                               // 0x30
    int nC;                                 // 0x38
};

// 0x00000001407E7C40
Backend_1407E7C40* sub_00000001407E7C40(Backend_1407E7C40* pThis)
{
    pThis->pVtbl = g_0000000141755930;
    new (&pThis->tName) NameRef_0000000140613F70("pk_compiler");
    pThis->nVersion = 1;
    pThis->szId = "CPU_VM";
    pThis->szDescription = "CompilerBackend CPU VM";
    pThis->pA = nullptr;
    pThis->pB = nullptr;
    pThis->nC = 0;
    return pThis;
}

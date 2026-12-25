extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentProcessId();
bool sub_0000000141322870(void** ppTag, void* pBuffer, int* pSize);   // 0x0000000141322870
void sub_0000000141322750(void* pUnused, void* pA, int nB);   // 0x0000000141322750
struct Result_141321F90;
void sub_0000000141322910(void* pTarget, Result_141321F90* pResult);   // 0x0000000141322910
unsigned char sub_00000001413229E0();   // 0x00000001413229E0
struct Context_141321D60
{
    int nMagic;                             // 0x00
    int nProcessId;                          // 0x04
    void* p08;                              // 0x08
    void (*pfn10)(void*, void*, int);                        // 0x10
    bool (*pfn18)(void**, void*, int*);                        // 0x18
    void (*pfn20)(void*, Result_141321F90*);                        // 0x20
    unsigned char (*pfn28)();                        // 0x28
    int n30;                                // 0x30
};

// Sets up the context for this process with its four callbacks.
// 0x0000000141321D60
bool sub_0000000141321D60(Context_141321D60* pContext, int nValue)
{
    pContext->nMagic = 0x1BEEF;
    pContext->p08 = nullptr;
    pContext->nProcessId = GetCurrentProcessId();
    pContext->pfn18 = sub_0000000141322870;
    pContext->pfn10 = sub_0000000141322750;
    pContext->pfn20 = sub_0000000141322910;
    pContext->pfn28 = sub_00000001413229E0;
    pContext->n30 = nValue;
    return true;
}

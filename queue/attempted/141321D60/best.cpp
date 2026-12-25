extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentProcessId();
void sub_0000000141322870();   // 0x0000000141322870
void sub_0000000141322750();   // 0x0000000141322750
void sub_0000000141322910();   // 0x0000000141322910
unsigned char sub_00000001413229E0();   // 0x00000001413229E0
struct Context_141321D60
{
    int nMagic;                             // 0x00
    int nProcessId;                          // 0x04
    void* p08;                              // 0x08
    void (*pfn10)();                        // 0x10
    void (*pfn18)();                        // 0x18
    void (*pfn20)();                        // 0x20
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

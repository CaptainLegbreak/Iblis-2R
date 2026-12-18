// Profiler (D2R): calls the callback (+0x00) with the context (+0x08) and returns 0.

struct sub_00000001412A63D0_Callback
{
    void (*pfCallback)(void* pContext);              // +0x00
    void* pContext;                                  // +0x08
};

// 0x00000001412A63D0
int sub_00000001412A63D0(sub_00000001412A63D0_Callback* pCallback)
{
    pCallback->pfCallback(pCallback->pContext);
    return 0;
}

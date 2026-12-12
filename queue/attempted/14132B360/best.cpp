extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern void* g_0000000141EBD620;   // 0x0000000141EBD620
struct State_000000014132B360
{
    char pad0[0xA8];
    unsigned int nLow : 4;
    unsigned int bTrace : 28;
    char padAC[0x179 - 0xAC];
    bool bReady;
};
struct Owner_000000014132B360 { char pad0[0x28]; State_000000014132B360* pState; };

// 0x000000014132B360
bool sub_000000014132B360(Owner_000000014132B360** ppOwner)
{
    Owner_000000014132B360* pOwner = *ppOwner;
    State_000000014132B360* pState = pOwner->pState;
    if (pState && (pState->bTrace & 1))
    {
        void* pTrace = g_0000000141EBD620;
        if (pTrace)
            GetCurrentThreadId();
    }
    return pOwner->pState->bReady;
}

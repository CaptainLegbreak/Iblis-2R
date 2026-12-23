extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct ThreadState_14005A580
{
    ThreadState_14005A580();
    unsigned int nValue;                    // 0x00
};

struct Context_141329A30
{
    char unk0x000[0xA8];
    unsigned int nFlags;                    // 0xA8

    bool IsOverride() const
    {
        return (nFlags >> 4) & 1;
    }
    char unk0x0AC[0x17C - 0x0AC];
    int nMinLevel;                          // 0x17C
};

extern "C" __declspec(thread)
bool __tls_guard;   // 0x000000014182CC8C
extern "C" void __dyn_tls_on_demand_init() noexcept;   // 0x000000014156E94C
extern thread_local ThreadState_14005A580 g_000000014182DE64;   // 0x000000014182DE64
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
struct Shared_141320630;
extern Shared_141320630 g_0000000141EBD580;   // 0x0000000141EBD580

// Whether a message of this level passes: levels below 4 never do; on a thread other than the owner the
// thread's own threshold decides, otherwise the context's.
// 0x0000000141329A30
bool sub_0000000141329A30(int nLevel)
{
    if (nLevel < 4)
        return false;

    if (g_0000000141EBD620 && g_0000000141EBD620 != GetCurrentThreadId())
        return (unsigned int)nLevel >= g_000000014182DE64.nValue;

    Context_141329A30* pContext = (Context_141329A30*)(*(void**)&g_0000000141EBD580);
    if (pContext && pContext->IsOverride())
    {
        if (g_0000000141EBD620)
            GetCurrentThreadId();
        pContext = (Context_141329A30*)(*(void**)&g_0000000141EBD580);
    }
    return nLevel >= pContext->nMinLevel;
}

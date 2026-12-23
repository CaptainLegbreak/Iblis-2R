// iblis: std:c++17
// Returns the shared allocator adapter (forwarding to the engine allocator through sub_140B2F160), built in place in
// static storage on first use.
inline void* __cdecl operator new(unsigned long long, void* pWhere) { return pWhere; }

void* sub_0000000140B2F160(void* pContext, void* pSize, void* pAlign, void* pExtra);   // 0x0000000140B2F160
extern const char g_0000000141777410[];   // 0x0000000141777410

struct Hooks_140B40DC0
{
    const void* pVtbl;                      // 0x00
    void* (*pfnAlloc)(void*, void*, void*, void*);   // 0x08
    void* pContext;                         // 0x10

    Hooks_140B40DC0(void* (*pfn)(void*, void*, void*, void*))
    {
        pContext = nullptr;
        pfnAlloc = pfn;
        pVtbl = g_0000000141777410;
    }
};

struct Storage_140B2F0D0
{
    void* aWords[3];
};

// 0x0000000140B2F0D0
Hooks_140B40DC0* sub_0000000140B2F0D0()
{
    static Storage_140B2F0D0 s_tStorage;
    static Hooks_140B40DC0* s_pAdapter = __builtin_launder(new (&s_tStorage) Hooks_140B40DC0(sub_0000000140B2F160));
    return s_pAdapter;
}

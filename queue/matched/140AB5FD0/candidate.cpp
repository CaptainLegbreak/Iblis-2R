// iblis: std:c++17
// Returns the shared allocator adapter (forwarding to the engine allocator through sub_140A9F370), built in place in
// static storage on first use.
inline void* __cdecl operator new(unsigned long long, void* pWhere) { return pWhere; }

void* sub_0000000140A9F370(void* pContext, void* pSize, void* pAlign, void* pExtra);   // 0x0000000140A9F370
extern const char g_000000014168A1C0[];   // 0x000000014168A1C0

struct Adapter_140AB5FD0
{
    const void* pVtbl;                      // 0x00
    void* (*pfnAlloc)(void*, void*, void*, void*);   // 0x08
    void* pContext;                         // 0x10

    Adapter_140AB5FD0(void* (*pfn)(void*, void*, void*, void*))
    {
        pContext = nullptr;
        pfnAlloc = pfn;
        pVtbl = g_000000014168A1C0;
    }
};

struct Storage_140AB5FD0
{
    void* aWords[3];
};

// 0x0000000140AB5FD0
Adapter_140AB5FD0* sub_0000000140AB5FD0()
{
    static Storage_140AB5FD0 s_tStorage;
    static Adapter_140AB5FD0* s_pAdapter = __builtin_launder(new (&s_tStorage) Adapter_140AB5FD0(sub_0000000140A9F370));
    return s_pAdapter;
}

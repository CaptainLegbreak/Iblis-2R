// iblis: std:c++17
// Returns the shared allocator adapter (forwarding to the engine allocator through sub_140B2F160), built in place in
// static storage on first use.
inline void* __cdecl operator new(unsigned long long, void* pWhere) { return pWhere; }

void* sub_0000000140B2F160(void* pContext, unsigned long long nSize, unsigned long long nAlign, void* pExtra);   // 0x0000000140B2F160
extern const char g_00000001417773E0[];   // 0x00000001417773E0

struct Adapter_140B2F040
{
    const void* pVtbl;                      // 0x00
    void* (*pfnAlloc)(void*, unsigned long long, unsigned long long, void*);   // 0x08
    void* pContext;                         // 0x10

    Adapter_140B2F040(void* (*pfn)(void*, unsigned long long, unsigned long long, void*))
    {
        pContext = nullptr;
        pfnAlloc = pfn;
        pVtbl = g_00000001417773E0;
    }
};

struct Storage_140B2F040
{
    void* aWords[3];
};

// 0x0000000140B2F040
Adapter_140B2F040* sub_0000000140B2F040()
{
    static Storage_140B2F040 s_tStorage;
    static Adapter_140B2F040* s_pAdapter = new (&s_tStorage) Adapter_140B2F040(sub_0000000140B2F160);
    return s_pAdapter;
}

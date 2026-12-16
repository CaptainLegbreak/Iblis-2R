struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern const char g_000000014173CB78[];   // 0x000000014173CB78
void sub_000000014173CBA8();   // 0x000000014173CBA8

// A lockable registry: two pointers and a count, guarded by an SRW lock.
struct RegistryBase_1406DC3E0
{
    const void* pVtbl;      // 0x00
    void* pFirst;           // 0x08
    void* pLast;            // 0x10
    void* pEnd;             // 0x18

    RegistryBase_1406DC3E0() : pVtbl(g_000000014173CB78), pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
};

struct Registry_1406DC3E0 : RegistryBase_1406DC3E0
{
    void* pUnknown20;       // 0x20
    _RTL_SRWLOCK tLock;     // 0x28

    Registry_1406DC3E0()
    {
        InitializeSRWLock(&tLock);
        pVtbl = g_000000014173CB78;   // the derived class's vtable (identical, folded)
    }
    ~Registry_1406DC3E0()
    {
        pVtbl = (const void*)sub_000000014173CBA8;   // the base's vtable
    }
};

// The registry singleton (a thread-safe function-local static).
// 0x00000001406DC3E0
Registry_1406DC3E0* sub_00000001406DC3E0()
{
    static Registry_1406DC3E0 s_tRegistry;
    return &s_tRegistry;
}

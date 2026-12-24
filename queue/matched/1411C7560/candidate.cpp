typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern void* g_00000001416DE220[];   // 0x00000001416DE220

// A small protobuf message (0x28 bytes).
struct Msg_00000001411C7560
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    int n10;                            // 0x10
    int n14;
    int n18;
    int n1C;
    int n20;
    Msg_00000001411C7560()
    {
        pVtbl = g_00000001416DE220;
        pMetadata = 0;
        n14 = 0; n18 = 0; n1C = 0; n20 = 0;
        n10 = 0;
    }
};

struct Owner_00000001411C7560
{
    char pad0[0x18];
    Msg_00000001411C7560* pValue;       // 0x18
    int nCase;                          // 0x20
};

// Returns the oneof message, making it (case 2) if another case is set.
// 0x00000001411C7560
Msg_00000001411C7560* sub_00000001411C7560(Owner_00000001411C7560* pThis)
{
    if (pThis->nCase != 2)
    {
        pThis->nCase = 2;
        void* pMemory = GetAllocator()->Allocate(sizeof(Msg_00000001411C7560), 0x10);
        pThis->pValue = pMemory ? new (pMemory) Msg_00000001411C7560() : 0;
    }
    return pThis->pValue;
}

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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// A small protobuf message (0x28 bytes).
struct Msg_000000014124BF00
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    int n10;                            // 0x10
    int n14;
    int n18;
    int n1C;
    int n20;
    Msg_000000014124BF00()
    {
        pVtbl = g_00000001417CBF80;
        pMetadata = 0;
        n14 = 0; n18 = 0; n1C = 0; n20 = 0;
        n10 = 0;
    }
};

struct Owner_000000014124BF00
{
    char pad0[0x18];
    Msg_000000014124BF00* pValue;       // 0x18
    int nCase;                          // 0x20
};

// Returns the oneof message, making it (case 2) if another case is set.
// 0x000000014124BF00
Msg_000000014124BF00* sub_000000014124BF00(Owner_000000014124BF00* pThis)
{
    if (pThis->nCase != 2)
    {
        pThis->nCase = 2;
        void* pMemory = GetAllocator()->Allocate(sizeof(Msg_000000014124BF00), 0x10);
        pThis->pValue = pMemory ? new (pMemory) Msg_000000014124BF00() : 0;
    }
    return pThis->pValue;
}

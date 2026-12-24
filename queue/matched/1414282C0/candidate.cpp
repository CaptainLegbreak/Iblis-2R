struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern void* g_000000014172F7A8[];   // 0x000000014172F7A8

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

class Inner_1414282C0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Inner_1414282C0* Clone();
};

struct Wrapper_1414282C0
{
    const void* pVtbl;                      // 0x00
    Inner_1414282C0* pInner;                // 0x08

    Wrapper_1414282C0(Inner_1414282C0* pClone)
    {
        pVtbl = g_000000014172F7A8;
        pInner = pClone;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Clones the wrapper: allocates a new one on the default allocator around a clone of the inner object; null when the
// allocation fails.
// 0x00000001414282C0
Wrapper_1414282C0* sub_00000001414282C0(const Wrapper_1414282C0* pThis)
{
    void* pMemory = GetAllocator()->Allocate(0x10, 0x10);
    if (pMemory)
        return new (pMemory) Wrapper_1414282C0(pThis->pInner->Clone());
    return nullptr;
}

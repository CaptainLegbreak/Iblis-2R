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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern void* g_000000014181C410[];   // 0x000000014181C410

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

class Inner_1414B68F0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Inner_1414B68F0* Clone();
};

struct Wrapper_1414B68F0
{
    const void* pVtbl;                      // 0x00
    Inner_1414B68F0* pInner;                // 0x08

    Wrapper_1414B68F0(Inner_1414B68F0* pClone)
    {
        pVtbl = g_000000014181C410;
        pInner = pClone;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Clones the wrapper: allocates a new one on the default allocator around a clone of the inner object; null when the
// allocation fails.
// 0x00000001414B68F0
Wrapper_1414B68F0* sub_00000001414B68F0(const Wrapper_1414B68F0* pThis)
{
    void* pMemory = GetAllocator()->Allocate(0x10, 0x10);
    if (pMemory)
        return new (pMemory) Wrapper_1414B68F0(pThis->pInner->Clone());
    return nullptr;
}

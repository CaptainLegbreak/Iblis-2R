struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

// The inlined operator new/delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct State_140D56BA0
{
    bool bReady;                     // 0x00
    int nCount;                      // 0x04
    void* pFirst;                    // 0x08
    void* pSecond;                   // 0x10

    State_140D56BA0() : bReady(false), nCount(0), pFirst(0), pSecond(0) {}
};

extern State_140D56BA0* g_0000000141F64C20;   // 0x0000000141F64C20

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// Returns the shared state, allocating it empty (0x18 bytes, 16-aligned) on first use.
// 0x0000000140D56BA0
State_140D56BA0* sub_0000000140D56BA0()
{
    if (!g_0000000141F64C20)
    {
        State_140D56BA0* pState = static_cast<State_140D56BA0*>(GetAllocator()->Alloc(0x18, 0x10));
        if (pState)
            pState = new (pState) State_140D56BA0();
        else
            pState = 0;
        g_0000000141F64C20 = pState;
    }
    return g_0000000141F64C20;
}

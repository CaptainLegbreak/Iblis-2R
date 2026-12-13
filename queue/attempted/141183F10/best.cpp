extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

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
extern const char g_00000001417CB230[];   // 0x00000001417CB230

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Object_141183F10
{
    Object_141183F10() : pVtbl(g_00000001417CB230)
    {
        p08 = 0;
        p10 = 0;
        memset(&p18, 0, sizeof(p18));
    }

    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
};

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// Allocates the object from the default allocator and constructs it empty.
// 0x0000000141183F10
Object_141183F10* sub_0000000141183F10()
{
    void* pMemory = GetAllocator()->Alloc(0x20, 0x10);
    Object_141183F10* pObject = nullptr;
    if (pMemory)
        pObject = new (pMemory) Object_141183F10();
    return pObject;
}

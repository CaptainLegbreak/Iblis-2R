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

extern char g_00000001417DA768[];   // 0x00000001417DA768

struct Object_1411F3050
{
    const void* volatile pVtbl;      // 0x00, volatile stands in for the compiler-written vptr
    void* p08;                       // 0x08
    void* p10;                       // 0x10
    void* p18;                       // 0x18
    void* p20;                       // 0x20
    void* p28;                       // 0x28
    int nState;                      // 0x30

    Object_1411F3050() : pVtbl(g_00000001417DA768), p08(0), p10(0), p18(0), p20(0), p28(0), nState(1) {}
};

inline void* operator new(unsigned long long, void* p) { return p; }
inline void operator delete(void*, void*) {}

// Allocates and constructs the object (five empty pointers, state 1); returns null when the allocation fails.
// 0x00000001411F3050
Object_1411F3050* sub_00000001411F3050()
{
    void* p = GetAllocator()->Alloc(0x38, 0x10);
    return p ? new (p) Object_1411F3050 : 0;
}

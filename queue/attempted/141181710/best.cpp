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
extern const char g_00000001417CC148[];   // 0x00000001417CC148

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Object_141181710
{
    Object_141181710() : pVtbl(g_00000001417CC148)
    {
        p08 = 0;
        memset(&p10, 0, reinterpret_cast<char*>(&n22) - reinterpret_cast<char*>(&p10) + sizeof(n22));
    }

    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    short n20;                              // 0x20
    char n22;                               // 0x22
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
// 0x0000000141181710
Object_141181710* sub_0000000141181710()
{
    void* pMemory = GetAllocator()->Alloc(0x28, 0x10);
    Object_141181710* pObject = nullptr;
    if (pMemory)
        pObject = new (pMemory) Object_141181710();
    return pObject;
}

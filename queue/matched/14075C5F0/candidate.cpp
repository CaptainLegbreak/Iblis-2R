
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

extern const char g_0000000141752258[];   // 0x0000000141752258

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Object_14075C5F0
{
    Object_14075C5F0()
    {
        pVtbl = g_0000000141752258;
        pFirst = 0;
        pThird = 0;
        pFourth = 0;
        nFifth = 0;
        pSecond = 0;
        pSixth = 0;
        pSeventh = 0;
        nEighth = 0;
    }

    const void* pVtbl;                      // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    void* pThird;                           // 0x18
    void* pFourth;                          // 0x20
    int nFifth;                             // 0x28
    void* pSixth;                           // 0x30
    void* pSeventh;                         // 0x38
    int nEighth;                            // 0x40
};

// Allocates a 0x48-byte object through the default allocator and initialises it with its vtable and zeroed fields.
// 0x000000014075C5F0
Object_14075C5F0* sub_000000014075C5F0()
{
    void* pMemory = GetAllocator()->Alloc(0x48, 16);
    return pMemory ? new (pMemory) Object_14075C5F0() : nullptr;
}

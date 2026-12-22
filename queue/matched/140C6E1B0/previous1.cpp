// Sets the dirty flag and replaces the owned object with a fresh one (0x30 bytes, 16-aligned, from the default
// allocator) built with 0x10, deleting the old one.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct Object_0000000140C6E1B0
{
    virtual ~Object_0000000140C6E1B0();
};

struct Buffer_0000000140C6E1B0
{
    const void* pVtbl;                      // 0x00
    int nCapacity;                          // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28

    Buffer_0000000140C6E1B0(int n)
    {
        nCapacity = n;
        pVtbl = g_00000001417320E0;
        p10 = 0;
        p18 = 0;
        p20 = 0;
        n28 = 0;
    }
};

typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Owner_0000000140C6E1B0
{
    char a00[0x40];
    Object_0000000140C6E1B0* pBuffer;       // 0x40
    bool bDirty;                            // 0x48
};

// 0x0000000140C6E1B0
void sub_0000000140C6E1B0(Owner_0000000140C6E1B0* pThis)
{
    pThis->bDirty = true;
    void* pMemory = GetAllocator()->Alloc(0x30, 0x10);
    Object_0000000140C6E1B0* pNew = pMemory ? reinterpret_cast<Object_0000000140C6E1B0*>(new (pMemory) Buffer_0000000140C6E1B0(0x10)) : 0;
    Object_0000000140C6E1B0* pOld = pThis->pBuffer;
    pThis->pBuffer = pNew;
    if (pOld)
        delete pOld;
}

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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct Object_0000000140BF2D60
{
    virtual ~Object_0000000140BF2D60();
};

struct Buffer_0000000140BF2D60
{
    const void* pVtbl;                      // 0x00
    int nCapacity;                          // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28

    Buffer_0000000140BF2D60(int n)
    {
        nCapacity = n;
        pVtbl = g_0000000141645A60;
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

struct Owner_0000000140BF2D60
{
    char a00[0x40];
    Object_0000000140BF2D60* pBuffer;       // 0x40
    bool bDirty;                            // 0x48
};

// 0x0000000140BF2D60
void sub_0000000140BF2D60(Owner_0000000140BF2D60* pThis)
{
    pThis->bDirty = true;
    void* pMemory = GetAllocator()->Alloc(0x30, 0x10);
    Object_0000000140BF2D60* pNew = pMemory ? reinterpret_cast<Object_0000000140BF2D60*>(new (pMemory) Buffer_0000000140BF2D60(0x10)) : 0;
    Object_0000000140BF2D60* pOld = pThis->pBuffer;
    pThis->pBuffer = pNew;
    if (pOld)
        delete pOld;
}

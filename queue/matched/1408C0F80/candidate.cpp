// The scalar deleting destructor of an object derived from the two-base Object_1408CADA0: frees its buffer
// through the free hook, destroys its four members from last to first, runs the base destructor, then frees
// itself through the game allocator when asked.
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Object_1408CADA0
{
    char aData[0x348];
    ~Object_1408CADA0();   // 0x00000001408C6AF0
};

struct Member_140E5B7E0
{
    char aData[0x170];
    ~Member_140E5B7E0();   // 0x0000000140E5B7E0
};

struct Loader_140E57790
{
    char aData[0xD8];
    ~Loader_140E57790();   // 0x0000000140E57790
};

struct Member_1408C0E20
{
    char aData[0x258];
    ~Member_1408C0E20();   // 0x00000001408C0E20
};

struct Member_1408C0ED0
{
    char aData[0x220];
    ~Member_1408C0ED0();   // 0x00000001408C0ED0
};

extern const char g_0000000141670740[];   // 0x0000000141670740
extern const char g_00000001416703E0[];   // 0x00000001416703E0

struct Object_1408C0F80
{
    const void* pVtbl;                      // 0x000
    const void* pBaseVtbl;                  // 0x008
    char unk0x010[0x348 - 0x010];
    Member_140E5B7E0 t348;                  // 0x348
    Loader_140E57790 tLoader;               // 0x4B8
    Member_1408C0E20 t590;                  // 0x590
    Member_1408C0ED0 t7E8;                  // 0x7E8
    void* pBuffer;                          // 0xA08
};

// 0x00000001408C0F80
Object_1408C0F80* sub_00000001408C0F80(Object_1408C0F80* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141670740;
    pThis->pBaseVtbl = g_00000001416703E0;
    if (pThis->pBuffer)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pThis->pBuffer, 0);
        else
            sub_0000000140771F10(pThis->pBuffer, 0);
        pThis->pBuffer = nullptr;
    }
    pThis->t7E8.~Member_1408C0ED0();
    pThis->t590.~Member_1408C0E20();
    pThis->tLoader.~Loader_140E57790();
    pThis->t348.~Member_140E5B7E0();
    reinterpret_cast<Object_1408CADA0*>(pThis)->~Object_1408CADA0();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}

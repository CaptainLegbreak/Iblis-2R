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

struct Counted_14093FBF0
{
    virtual ~Counted_14093FBF0();
    long volatile nRefs;            // 0x08
};
struct Handle_0000000140F23F80
{
    Counted_14093FBF0* pObject;     // 0x00
};
void sub_000000014093FBF0(Handle_0000000140F23F80* pHandle);   // 0x000000014093FBF0

extern const char g_0000000141673DC8[];   // 0x0000000141673DC8
extern const char g_0000000141673EA8[];   // 0x0000000141673EA8

struct Object_14093B9F0
{
    const void* pVtbl;              // 0x00
    unsigned char pad8[0x10];
    Handle_0000000140F23F80 handle;        // 0x18
    unsigned char pad20[0x10];
    void* pBuffer;                  // 0x30
};

// Scalar deleting destructor (compiler-made in the original): frees the buffer through the free hook,
// drops to the base vtable, releases the handle, then frees the object when bit 0 is set.
// 0x000000014093B9F0
Object_14093B9F0* sub_000000014093B9F0(Object_14093B9F0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141673EA8;
    if (pThis->pBuffer)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pThis->pBuffer, 0);
        else
            sub_0000000140771F10(pThis->pBuffer, 0);
        pThis->pBuffer = nullptr;
    }
    pThis->pVtbl = g_0000000141673DC8;
    sub_000000014093FBF0(&pThis->handle);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}

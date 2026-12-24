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
extern const char g_00000001416CCB08[];   // 0x00000001416CCB08
extern void* g_00000001416872C0[];   // 0x00000001416872C0

struct Object_140F5AE00
{
    const void* pVtbl;                      // 0x00
    char aUnknown08[0x28];
    void* pBuffer;                          // 0x30
    char aUnknown38[0x08];
    unsigned int nCount;                    // 0x40
};

// Scalar deleting destructor: frees the buffer through the installed free hook (or the default free), clears it,
// restores the base vtable, then frees the object through the default allocator when bit 0 of the flags is set.
// 0x0000000140F5AE00
Object_140F5AE00* sub_0000000140F5AE00(Object_140F5AE00* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416CCB08;
    if (pObject->pBuffer)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pObject->pBuffer, 0);
        else
            sub_0000000140771F10(pObject->pBuffer, 0);
    }
    pObject->pBuffer = 0;
    pObject->nCount = 0;
    pObject->pVtbl = (const char*)g_00000001416872C0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}

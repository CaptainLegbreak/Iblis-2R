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

// The inlined operator delete: installs the default allocator on first use.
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

extern const char g_00000001416C25F8[];   // 0x00000001416C25F8
extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct Object_140E83360
{
    const void* pVtbl;                               // 0x00
    char _unk0x8[0xC8];
    void* pBuffer;                                   // 0xD0
};

// Scalar deleting destructor: frees the buffer, falls back to the base vtable, then frees itself when bit 0 is set.
// 0x0000000140E83360
Object_140E83360* sub_0000000140E83360(Object_140E83360* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416C25F8;
    if (pObject->pBuffer)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pObject->pBuffer, 0);
        else
            sub_0000000140771F10(pObject->pBuffer, 0);
        pObject->pBuffer = nullptr;
    }
    pObject->pVtbl = g_0000000141645A60;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}

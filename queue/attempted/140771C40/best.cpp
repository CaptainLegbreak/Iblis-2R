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
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

extern const char g_000000014162FB10[];   // 0x000000014162FB10

struct Object_140771C40
{
    const void* pVtbl;          // 0x00
    char unk0x08[0x30];
    void* pBuffer;              // 0x38
};

// Scalar deleting destructor: frees the buffer through the default allocator, drops to the base vtable,
// then frees the object itself when asked.
// 0x0000000140771C40
Object_140771C40* sub_0000000140771C40(Object_140771C40* pObject, unsigned int nFlags)
{
    void* pBuffer = pObject->pBuffer;
    IAllocator* pAllocator = GetAllocator();
    if (pBuffer)
        pAllocator->Free(pBuffer);
    IAllocator* pDelete = g_0000000141E3F510;   // non-original: the global read before the vtable store, as the original does
    pObject->pVtbl = g_000000014162FB10;
    if (nFlags & 1)
    {
        if (!pDelete)
        {
            g_0000000141E3F448.pVtbl = g_000000014169B820;
            pDelete = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
            g_0000000141E3F510 = pDelete;
        }
        pDelete->Free(pObject);
    }
    return pObject;
}

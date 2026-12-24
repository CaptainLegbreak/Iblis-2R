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

// Frees a block through the installed free hook, or the default free when none is installed.
inline void FreeBlock_140EE7D60(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

extern const char g_00000001416C3890[];   // 0x00000001416C3890
extern const char g_00000001416C2CB8[];   // 0x00000001416C2CB8

// A buffer record: its storage is freed with it.
struct Buffer_140EE7D60
{
    void* pData;            // 0x00
};

// An object destroyed through its virtual destructor and then freed.
struct Owned_140EE7D60
{
    virtual void Destroy(int nFlags);
};

struct Object_140EE7D60
{
    const void* pVtbl;              // 0x00
    char a08[0x10];
    Buffer_140EE7D60* pBuffer;      // 0x18
    Owned_140EE7D60* pOwned;        // 0x20
};

// Scalar deleting destructor: frees the buffer record (its storage first), destroys and frees the owned object,
// restores the base vtable, then frees the object when bit 0 of the flags is set.
// 0x0000000140EE7D60
Object_140EE7D60* sub_0000000140EE7D60(Object_140EE7D60* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416C3890;
    Buffer_140EE7D60* pBuffer = pThis->pBuffer;
    if (pBuffer)
    {
        if (pBuffer->pData)
        {
            FreeBlock_140EE7D60(pBuffer->pData);
            pBuffer->pData = nullptr;
        }
        FreeBlock_140EE7D60(pBuffer);
    }
    Owned_140EE7D60* pOwned = pThis->pOwned;
    if (pOwned)
    {
        pOwned->Destroy(0);
        FreeBlock_140EE7D60(pOwned);
    }
    pThis->pVtbl = g_00000001416C2CB8;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}

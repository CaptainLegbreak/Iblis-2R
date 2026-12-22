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

extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_00000001417AFC38[];   // 0x00000001417AFC38
extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct Object_140F077B0
{
    const void* pVtbl;                               // 0x00
    char _unk0x8[0xA8];
    void* pBuffer;                                   // 0xB0
};

// Scalar deleting destructor: frees the buffer, falls back to the base vtable, then frees itself when bit 0 is set.
// 0x0000000140F077B0
Object_140F077B0* sub_0000000140F077B0(Object_140F077B0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417AFC38;
    if (pObject->pBuffer)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pObject->pBuffer, 0);
        else
            sub_00000001407E3030(pObject->pBuffer, 0);
        pObject->pBuffer = nullptr;
    }
    pObject->pVtbl = g_00000001417320E0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}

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

extern const char g_0000000141755EA8[];   // 0x0000000141755EA8
extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct Object_1407E9F50
{
    const void* pVtbl;
    char pad08[0xB8 - 0x08];
    void* pBuffer;                          // 0xB8
};

// Scalar deleting destructor (compiler-made in the original): frees the buffer through the free hook, resets the
// vtable to the base's, then frees the object when bit 0 is set.
// 0x00000001407E9F50
Object_1407E9F50* sub_00000001407E9F50(Object_1407E9F50* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141755EA8;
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

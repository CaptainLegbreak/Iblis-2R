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

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern const char g_00000001417BA0E0[];   // 0x00000001417BA0E0
extern const char g_00000001417743D0[];   // 0x00000001417743D0

struct Object_140FDF0D0
{
    const void* pVtbl;                      // 0x00
    char aUnknown08[0x28];
    void* pBuffer;                          // 0x30
    char aUnknown38[0x08];
    unsigned int nCount;                    // 0x40
};

// Scalar deleting destructor: frees the buffer through the installed free hook (or the default free), clears it,
// restores the base vtable, then frees the object through the default allocator when bit 0 of the flags is set.
// 0x0000000140FDF0D0
Object_140FDF0D0* sub_0000000140FDF0D0(Object_140FDF0D0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417BA0E0;
    if (pObject->pBuffer)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pObject->pBuffer, 0);
        else
            sub_00000001407E3030(pObject->pBuffer, 0);
    }
    pObject->pBuffer = 0;
    pObject->nCount = 0;
    pObject->pVtbl = g_00000001417743D0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}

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

struct Counted_1409B2840
{
    virtual ~Counted_1409B2840();
    long volatile nRefs;            // 0x08
};
struct Handle_1409B2840
{
    Counted_1409B2840* pObject;     // 0x00
};
void sub_00000001409B2840(Handle_1409B2840* pHandle);   // 0x00000001409B2840

extern const char g_00000001417610B8[];   // 0x00000001417610B8
extern const char g_00000001417610D8[];   // 0x00000001417610D8

struct Object_1409AE640
{
    const void* pVtbl;              // 0x00
    unsigned char pad8[0x10];
    Handle_1409B2840 handle;        // 0x18
    unsigned char pad20[0x10];
    void* pBuffer;                  // 0x30
};

// Scalar deleting destructor (compiler-made in the original): frees the buffer through the free hook,
// drops to the base vtable, releases the handle, then frees the object when bit 0 is set.
// 0x00000001409AE640
Object_1409AE640* sub_00000001409AE640(Object_1409AE640* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417610D8;
    if (pThis->pBuffer)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pThis->pBuffer, 0);
        else
            sub_00000001407E3030(pThis->pBuffer, 0);
        pThis->pBuffer = nullptr;
    }
    pThis->pVtbl = g_00000001417610B8;
    sub_00000001409B2840(&pThis->handle);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}

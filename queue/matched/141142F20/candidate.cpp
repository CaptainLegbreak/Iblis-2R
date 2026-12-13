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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417C5B70[];   // 0x00000001417C5B70
extern const char g_0000000141732180[];   // 0x0000000141732180

struct Object_141142F20
{
    const void* pVtbl;              // 0x00
    char pad08[0x40];               // 0x08
    void* pBuffer;                  // 0x48
    char pad50[9];                  // 0x50
    bool bOwnsBuffer;               // 0x59
};

void sub_0000000141143220(Object_141142F20* pObject);   // 0x0000000141143220

// 0x0000000141142F20
// Destructor body: runs the cleanup at 0x141143220, frees the buffer when owned, then drops to the base vtable.
void sub_0000000141142F20(Object_141142F20* pObject)
{
    pObject->pVtbl = g_00000001417C5B70;
    sub_0000000141143220(pObject);
    if (pObject->bOwnsBuffer)
    {
        void* pBuffer = pObject->pBuffer;
        IAllocator* pAllocator = GetAllocator();
        if (pBuffer)
            pAllocator->Free(pBuffer);
    }
    pObject->pVtbl = g_0000000141732180;
}

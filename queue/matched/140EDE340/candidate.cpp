struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* g_00000001417AE598[];   // 0x00000001417AE598
void sub_0000000140F0A650(void* p0);   // 0x0000000140F0A650
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_000000014171B3F0[];   // 0x000000014171B3F0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140EDE340
void* sub_0000000140EDE340(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001417AFCB8;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x18) = g_00000001417AE598;
    sub_0000000140F0A650(reinterpret_cast<char*>(pObject) + 0x30);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x18) = g_00000001417320E0;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014171B3F0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}

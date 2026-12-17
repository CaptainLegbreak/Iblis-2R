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

inline void operator delete(void* pMemory) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory) pAllocator->Free(pMemory);
}
// non-original: explicit source model of the compiler-made virtual-base deleting destructor.
struct VirtualBaseTable { int nReserved; int nOffset; };
struct VirtualBaseHead { VirtualBaseTable* pBase0; void* p8; VirtualBaseTable* pBase10; };
extern const char g_00000001417320B8[]; // 0x00000001417320B8
extern const char g_0000000141732110[]; // 0x0000000141732110
extern const char g_0000000141732030[]; // 0x0000000141732030
extern const char g_00000001417320E0[]; // 0x00000001417320E0
// 0x0000000140326A50
void* sub_0000000140326A50(char* pSubobject, unsigned int nFlags)
{
    char* pHead = pSubobject - 0x18;
    VirtualBaseHead* pObject = reinterpret_cast<VirtualBaseHead*>(pHead);
    *reinterpret_cast<const char**>(pHead + pObject->pBase0->nOffset) = g_00000001417320B8;
    *reinterpret_cast<const char**>(pHead + 0x10 + pObject->pBase10->nOffset) = g_0000000141732110;
    *reinterpret_cast<const char**>(pHead + pObject->pBase0->nOffset) = g_0000000141732030;
    *reinterpret_cast<const char**>(pSubobject) = g_00000001417320E0;
    if (nFlags & 1)
        operator delete(pHead);
    return pHead;
}

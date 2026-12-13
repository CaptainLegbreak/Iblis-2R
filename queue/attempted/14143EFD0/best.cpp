// Deleting destructor entered through the base at +0x80: destroys the whole object, then frees it through the default allocator when bit 0 is set.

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
struct Object_14143EFD0
{
    char aUnk00[0x80];
};

void sub_000000014143D410(Object_14143EFD0* pObject);   // 0x000000014143D410

inline void Delete(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
//   // 0x000000014143D410

// 0x000000014143EFD0
Object_14143EFD0* sub_000000014143EFD0(char* pSecondaryBase, unsigned int nFlags)
{
    Object_14143EFD0* pObject = reinterpret_cast<Object_14143EFD0*>(pSecondaryBase - 0x80);
    sub_000000014143D410(pObject);
    if (nFlags & 1)
        Delete(pObject);
    return pObject;
}

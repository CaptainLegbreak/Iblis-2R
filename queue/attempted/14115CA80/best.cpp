struct IAllocator_14115CA80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator_14115CA80
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator_14115CA80 g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator_14115CA80* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator_14115CA80* GetAllocator_14115CA80()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator_14115CA80*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_0000000141732030[];   // 0x0000000141732030
extern const char g_00000001417320E0[];   // 0x00000001417320E0
void sub_00000001403265B0(void* pMember);   // 0x1403265B0

struct Object_14115CA80
{
    char aBase[0x78];
};

struct Subobject_14115CA80
{
    char aPad[0x78];
};

// 0x000000014115CA80
void* sub_000000014115CA80(Subobject_14115CA80* pThis, unsigned int nFlags)
{
    char* pBase = reinterpret_cast<char*>(pThis) - sizeof(Object_14115CA80);
    sub_00000001403265B0(pBase + 0x10);
    const void* pVtbl = *reinterpret_cast<const void* const*>(pBase);
    int nOffset = *reinterpret_cast<const int*>(reinterpret_cast<const char*>(pVtbl) + 4);
    *reinterpret_cast<const char**>(pBase + nOffset) = g_0000000141732030;
    *reinterpret_cast<const char**>(pThis) = g_00000001417320E0;
    if (nFlags & 1)
    {
        if (pBase)
            GetAllocator_14115CA80()->Free(pBase);
    }
    return pBase;
}

// Destructor: frees the buffer at 0x18 to the default allocator, destroys the member at 0x08 and leaves the base
// vtable in place.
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

struct Member08_0000000141224560
{
    char unk0x00[0x10];
};

struct Object_0000000141224560
{
    void* volatile pVtbl;                   // 0x00
    Member08_0000000141224560 tMember08;    // 0x08
    void* pBuffer;                          // 0x18
};

extern void* g_00000001417E1048[];   // 0x00000001417E1048
extern char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// 0x0000000141224560
void sub_0000000141224560(Object_0000000141224560* pThis)
{
    void* pBuffer = pThis->pBuffer;
    pThis->pVtbl = g_00000001417E1048;
    IAllocator* pAllocator = GetAllocator();
    if (pBuffer)
        pAllocator->Free(pBuffer);
    sub_0000000140A7CCF0(&pThis->tMember08);
    pThis->pVtbl = g_000000014176C5F0;
}

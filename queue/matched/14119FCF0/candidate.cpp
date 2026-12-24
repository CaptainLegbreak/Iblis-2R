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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Member08_000000014119FCF0
{
    char unk0x00[0x10];
};

struct Object_000000014119FCF0
{
    void* volatile pVtbl;                   // 0x00
    Member08_000000014119FCF0 tMember08;    // 0x08
    void* pBuffer;                          // 0x18
};

extern void* g_00000001416F38D8[];   // 0x00000001416F38D8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// 0x000000014119FCF0
void sub_000000014119FCF0(Object_000000014119FCF0* pThis)
{
    void* pBuffer = pThis->pBuffer;
    pThis->pVtbl = g_00000001416F38D8;
    IAllocator* pAllocator = GetAllocator();
    if (pBuffer)
        pAllocator->Free(pBuffer);
    sub_0000000140A02FE0(&pThis->tMember08);
    pThis->pVtbl = (char*)g_000000014167F0C8;
}

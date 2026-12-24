// Scalar deleting destructor of a stream, entered through its virtual base.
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_000000014170CC98[];   // 0x000000014170CC98
extern const char g_000000014170CC90[];   // 0x000000014170CC90
struct Base_1412CCE00;
void sub_0000000141517038(Base_1412CCE00* pBase);   // 0x0000000141517038
// iblis: differs this unit's own view of the types; same registers and sizes

inline void FreeObject_1412CCE00(void* pObject)
{
    IAllocator* pAllocator = GetAllocator();
    if (pObject)
        pAllocator->Free(pObject);
}

struct Stream_1412CCE00
{
    const int* pVbTable;                    // 0x00, the second entry is the offset of the virtual base
};
struct Base_1412CCE00
{
    const void* pVtbl;
};

// 0x00000001412CCE00
void* sub_00000001412CCE00(Base_1412CCE00* pBase, unsigned int nFlags)
{
    Stream_1412CCE00* pStream = (Stream_1412CCE00*)((unsigned long long)pBase - 0x18);
    *(const void**)((char*)pBase - 0x18 + pStream->pVbTable[1]) = g_000000014170CC98;
    *(int*)((char*)pBase - 0x1C + pStream->pVbTable[1]) = pStream->pVbTable[1] - 0x18;
    pBase->pVtbl = g_000000014170CC90;
    sub_0000000141517038(pBase);
    if (nFlags & 1)
        FreeObject_1412CCE00((void*)((unsigned long long)pBase - 0x18));
    return pStream;
}

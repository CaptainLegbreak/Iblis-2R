// Scalar deleting destructor of a string stream, entered through its virtual base.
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

extern const char g_0000000141645B18[];   // 0x0000000141645B18
extern const char g_0000000141645A60[];   // 0x0000000141645A60
void sub_00000001402DD0C0(void* pBuffer);   // 0x00000001402DD0C0
// iblis: differs this unit's own view of the types; same registers and sizes

inline void FreeObject_140C04BB0(void* pObject)
{
    IAllocator* pAllocator = GetAllocator();
    if (pObject)
        pAllocator->Free(pObject);
}

struct Stream_140C04BB0
{
    const int* pVbTable;                    // 0x00, the second entry is the offset of the virtual base
};
struct Base_140C04BB0
{
    const void* pVtbl;
};

// 0x0000000140C04BB0
void* sub_0000000140C04BB0(Base_140C04BB0* pBase, unsigned int nFlags)
{
    Stream_140C04BB0* pStream = (Stream_140C04BB0*)((unsigned long long)pBase - 0x70);
    sub_00000001402DD0C0((char*)pBase - 0x68);
    *(const void**)((char*)pBase - 0x70 + pStream->pVbTable[1]) = g_0000000141645B18;
    pBase->pVtbl = g_0000000141645A60;
    if (nFlags & 1)
        FreeObject_140C04BB0((void*)((unsigned long long)pBase - 0x70));
    return pStream;
}

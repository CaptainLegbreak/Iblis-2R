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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417FABE0[];   // 0x00000001417FABE0
extern const char g_00000001417FAA30[];   // 0x00000001417FAA30
struct Base_1413582B0;
void sub_00000001415A56F8(Base_1413582B0* pBase);   // 0x00000001415A56F8
// iblis: differs this unit's own view of the types; same registers and sizes

inline void FreeObject_1413582B0(void* pObject)
{
    IAllocator* pAllocator = GetAllocator();
    if (pObject)
        pAllocator->Free(pObject);
}

struct Stream_1413582B0
{
    const int* pVbTable;                    // 0x00, the second entry is the offset of the virtual base
};
struct Base_1413582B0
{
    const void* pVtbl;
};

// 0x00000001413582B0
void* sub_00000001413582B0(Base_1413582B0* pBase, unsigned int nFlags)
{
    Stream_1413582B0* pStream = (Stream_1413582B0*)((unsigned long long)pBase - 0x18);
    *(const void**)((char*)pBase - 0x18 + pStream->pVbTable[1]) = g_00000001417FABE0;
    *(int*)((char*)pBase - 0x1C + pStream->pVbTable[1]) = pStream->pVbTable[1] - 0x18;
    pBase->pVtbl = g_00000001417FAA30;
    sub_00000001415A56F8(pBase);
    if (nFlags & 1)
        FreeObject_1413582B0((void*)((unsigned long long)pBase - 0x18));
    return pStream;
}

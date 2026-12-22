// Scalar deleting destructor of a file stream, entered through its virtual base.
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

extern const char g_0000000141732030[];   // 0x0000000141732030
extern const char g_00000001417320E0[];   // 0x00000001417320E0
void sub_0000000141142F20(void* pBuffer);   // 0x0000000141142F20
// iblis: differs this unit's own view of the types; same registers and sizes

inline void FreeObject_141342DD0(void* pObject)
{
    IAllocator* pAllocator = GetAllocator();
    if (pObject)
        pAllocator->Free(pObject);
}

struct Stream_141342DD0
{
    const int* pVbTable;                    // 0x00, the second entry is the offset of the virtual base
};
struct Base_141342DD0
{
    const void* pVtbl;
};

// 0x0000000141342DD0
void* sub_0000000141342DD0(Base_141342DD0* pBase, unsigned int nFlags)
{
    Stream_141342DD0* pStream = (Stream_141342DD0*)((unsigned long long)pBase - 0x80);
    sub_0000000141142F20((char*)pBase - 0x70);
    *(const void**)((char*)pBase - 0x80 + pStream->pVbTable[1]) = g_0000000141732030;
    pBase->pVtbl = g_00000001417320E0;
    if (nFlags & 1)
        FreeObject_141342DD0((void*)((unsigned long long)pBase - 0x80));
    return pStream;
}

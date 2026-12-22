// iblis: eh:sc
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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Part_140B25150
{
    char aData[0x20];
    ~Part_140B25150();   // 0x0000000140B2B9C0
};
struct Slot_140B25150
{
    char aData[0x20];
    ~Slot_140B25150() noexcept(false);   // 0x0000000140B29FF0
};
struct Slots_140B25150
{
    Slot_140B25150 aSlots[16];
    ~Slots_140B25150() noexcept {}
};
struct Object_140B25150
{
    Part_140B25150 tHead;
    Slots_140B25150 tSlots;
    char pad220[8];
    Part_140B25150 tTail;

};
// 0x0000000140B25150
void sub_0000000140B25150(Object_140B25150** ppObject) noexcept
{
    Object_140B25150* p = *ppObject;
    if (p)
    {
        p->~Object_140B25150();
        GetAllocator()->Free(p);
    }
}

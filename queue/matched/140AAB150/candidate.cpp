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

struct Part_140AAB150
{
    char aData[0x20];
    ~Part_140AAB150();   // 0x0000000140AB1920
};
struct Slot_140AAB150
{
    char aData[0x20];
    ~Slot_140AAB150() noexcept(false);   // 0x0000000140AAFF50
};
struct Slots_140AAB150
{
    Slot_140AAB150 aSlots[16];
    ~Slots_140AAB150() noexcept {}
};
struct Object_140AAB150
{
    Part_140AAB150 tHead;
    Slots_140AAB150 tSlots;
    char pad220[8];
    Part_140AAB150 tTail;

};
// 0x0000000140AAB150
void sub_0000000140AAB150(Object_140AAB150** ppObject) noexcept
{
    Object_140AAB150* p = *ppObject;
    if (p)
    {
        p->~Object_140AAB150();
        GetAllocator()->Free(p);
    }
}

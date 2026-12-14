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

struct Part_140B25150
{
    char aData[0x20];
    ~Part_140B25150() noexcept(false);   // 0x0000000140B2B9C0
    // iblis: differs it is the destructor of the 0x20-byte part, which the forwarding unit declares as a plain void()
};

struct Slot_140B25150
{
    char aData[0x20];
    ~Slot_140B25150() noexcept(false);   // 0x0000000140B29FF0
};

struct Object_140B25150
{
    Part_140B25150 tHead;                // 0x000
    Slot_140B25150 aSlots[16];           // 0x020
    char pad220[8];
    Part_140B25150 tTail;                // 0x228
};

// Deleter of an owning pointer: destroys the object (tail part, the 16 slots, head part) and frees it.
// 0x0000000140B25150
void sub_0000000140B25150(Object_140B25150** ppObject)
{
    Object_140B25150* p = *ppObject;
    if (p)
    {
        p->~Object_140B25150();
        GetAllocator()->Free(p);
    }
}

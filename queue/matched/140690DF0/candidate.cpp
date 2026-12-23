// Sends the interface a named event built from two hashed names, then frees any data
// the handler attached.
extern const char g_0000000141740EF9[];   // 0x0000000141740EF9
extern const char g_000000014171DD21[];   // 0x000000014171DD21
unsigned long long sub_00000001400649B0(const char*, unsigned long long); // 0x00000001400649B0

struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address

struct NamedEvent_140690DF0
{
    unsigned long long nName;               // 0x00
    unsigned long long nScope;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18
};

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(NamedEvent_140690DF0* pEvent);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
// iblis: differs here the interface is called through its vtable

// 0x0000000140690DF0
void sub_0000000140690DF0()
{
    const unsigned long long nScope = sub_00000001400649B0(g_0000000141740EF9, 0xAF64084C86023750ULL);
    const unsigned long long nName = sub_00000001400649B0(g_000000014171DD21, 0xAF64034C86022ED1ULL);
    UI* pUI = g_0000000141EF6910;
    NamedEvent_140690DF0 tEvent;
    tEvent.pData = 0;
    tEvent.bOwned = true;
    tEvent.nName = nName;
    tEvent.nScope = nScope;
    if (pUI)
    {
        pUI->Send(&tEvent);
        if (tEvent.pData)
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(tEvent.pData);
    }
}

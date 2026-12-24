// Sends the interface a named event built from two hashed names, then frees any data
// the handler attached.
extern const char g_0000000141653EA9[];   // 0x0000000141653EA9
extern const char g_0000000141631C01[];   // 0x0000000141631C01
unsigned long long sub_000000014005FAB0(const char*, unsigned long long); // 0x000000014005FAB0

struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct NamedEvent_1406212D0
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
    virtual void Send(NamedEvent_1406212D0* pEvent);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// 0x00000001406212D0
void sub_00000001406212D0()
{
    const unsigned long long nScope = sub_000000014005FAB0(g_0000000141653EA9, 0xAF64084C86023750ULL);
    const unsigned long long nName = sub_000000014005FAB0(g_0000000141631C01, 0xAF64034C86022ED1ULL);
    UI* pUI = g_0000000141E076A8;
    NamedEvent_1406212D0 tEvent;
    tEvent.pData = 0;
    tEvent.bOwned = true;
    tEvent.nName = nName;
    tEvent.nScope = nScope;
    if (pUI)
    {
        pUI->Send(&tEvent);
        if (tEvent.pData)
            (&g_0000000141998D18)->Free(tEvent.pData);
    }
}

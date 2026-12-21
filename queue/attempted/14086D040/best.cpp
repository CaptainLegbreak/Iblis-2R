void* sub_00000001408891E0();   // 0x00000001408891E0

void sub_00000001405452E0();   // 0x00000001405452E0
void sub_00000001408A60A0();   // 0x00000001408A60A0
void sub_00000001408A61E0();   // 0x00000001408A61E0

struct Registry_000000014086D040
{
    char aUnk00[0x80];
    void* pHead;                            // 0x80
};

struct alignas(16) Pair_000000014086D040
{
    void* pNext;                            // 0x00
    void* pHandle;                          // 0x08
};

struct Entry_000000014086D040
{
    int nValue;                             // 0x00
    Registry_000000014086D040* pRegistry;   // 0x08
    Pair_000000014086D040 tLink = {};       // 0x10
    bool bFlag = false;                     // 0x20
    void (*pfnFirst)() = sub_00000001405452E0;   // 0x28
    void (*pfnSecond)() = sub_00000001408A60A0;  // 0x30
    void (*pfnThird)() = sub_00000001408A61E0;   // 0x38

    explicit Entry_000000014086D040(Registry_000000014086D040* p) : pRegistry(p) { nValue = 0; }
};

// Registers this function's static entry with the registry (once), stores the value and links the entry at the head
// of the registry's list; hands back the entry's handle slot.
// 0x000000014086D040
void** sub_000000014086D040(void* pUnused, void** pOut, int nValue)
{
    Registry_000000014086D040* pRegistry = (Registry_000000014086D040*)sub_00000001408891E0();
    static Entry_000000014086D040 s_tEntry(pRegistry);
    s_tEntry.nValue = nValue;
    s_tEntry.tLink.pNext = pRegistry->pHead;
    pRegistry->pHead = &s_tEntry;
    *pOut = &s_tEntry.tLink.pHandle;
    return pOut;
}

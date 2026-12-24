struct SRWLock_140790870 { void* pPtr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLock_140790870* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLock_140790870* pLock);

extern unsigned int g_0000000141C48F60;   // 0x0000000141C48F60

typedef void (*Handler_140790870)(void* pContext, void* pItem, int nFlag);

struct Entry_140790870
{
    Handler_140790870 pfnHandler;           // 0x00
    void* pContext;                         // 0x08
};

struct Registry_140790870
{
    char pad00[0x28];
    void** ppItems;                         // 0x28
    unsigned int nItems;                    // 0x30
    char pad34[0x40 - 0x34];
    SRWLock_140790870 tLock;                // 0x40
    Entry_140790870* pEntries;              // 0x48
    unsigned int nEntries;                  // 0x50

    unsigned int Find(Handler_140790870 pfnHandler, void* pContext)
    {
        for (unsigned int i = 0; i < nEntries; ++i)
        {
            if (pEntries[i].pfnHandler == pfnHandler && pEntries[i].pContext == pContext)
                return i;
        }
        return g_0000000141C48F60;
    }

    void sub_0000000140790870(Handler_140790870 pfnHandler, void* pContext);
};

// Unregisters a handler under the lock (the last entry takes its place), then tells it about every item with a 1.
// 0x0000000140790870
void Registry_140790870::sub_0000000140790870(Handler_140790870 pfnHandler, void* pContext)
{
    Entry_140790870 tRemoved;
    tRemoved.pfnHandler = nullptr;
    tRemoved.pContext = nullptr;
    AcquireSRWLockExclusive(&tLock);
    unsigned int nIndex = Find(pfnHandler, pContext);
    if (nIndex != g_0000000141C48F60)
    {
        Entry_140790870 tEntry = pEntries[nIndex];
        --nEntries;
        if (nIndex != nEntries)
        {
            char* pTo = (char*)&pEntries[nIndex];
            const char* pFrom = (const char*)&pEntries[nEntries];
            for (unsigned long long n = 0; n < sizeof(Entry_140790870); ++n)
                pTo[n] = pFrom[n];
        }
        tRemoved = tEntry;
    }
    ReleaseSRWLockExclusive(&tLock);
    if (tRemoved.pfnHandler)
    {
        for (unsigned int i = 0; i < nItems; ++i)
            tRemoved.pfnHandler(tRemoved.pContext, ppItems[i], 1);
    }
}

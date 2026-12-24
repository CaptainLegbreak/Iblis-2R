struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Entry_14109F320
{
    char pad00[0x18];       // 0x00
    unsigned long long nId; // 0x18
    char pad20[0x38];       // 0x20
};

struct Registry_14109F320
{
    char pad00[0x78];          // 0x00
    Entry_14109F320* pEntries; // 0x78
    long long nCount;          // 0x80
    char pad88[0x328 - 0x88];  // 0x88
    CRITICAL_SECTION lock;     // 0x328
};

struct Key_14109F320
{
    char pad00[0x18]; // 0x00
    unsigned int nId; // 0x18
};

// Under the registry lock, reports whether an entry with the key's id is registered.
// 0x000000014109F320
bool sub_000000014109F320(Registry_14109F320* pRegistry, const Key_14109F320* pKey)
{ Registry_14109F320* k_pRegistry = pRegistry;
    EnterCriticalSection(&k_pRegistry->lock);
    Entry_14109F320* pEntry = k_pRegistry->pEntries;
    Entry_14109F320*& pEnd = *(Entry_14109F320**)&pRegistry; pEnd = k_pRegistry->pEntries + k_pRegistry->nCount;
    for (; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nId == pKey->nId)
            break;
    }
    bool bFound = pEntry != k_pRegistry->pEntries + k_pRegistry->nCount;
    LeaveCriticalSection(&k_pRegistry->lock);
    return bFound;
}

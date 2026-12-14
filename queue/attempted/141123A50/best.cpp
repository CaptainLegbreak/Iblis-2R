struct _RTL_CRITICAL_SECTION { void* DebugInfo; long LockCount; long RecursionCount; void* OwningThread; void* LockSemaphore; unsigned long long SpinCount; };
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Entry_141123A50
{
    char pad00[0x18];                       // 0x00
    unsigned long long nId;                 // 0x18
    char pad20[0x38];                       // 0x20
};

struct Registry_141123A50
{
    char pad00[0x78];                       // 0x00
    Entry_141123A50* pEntries;              // 0x78
    long long nCount;                       // 0x80
    char pad88[0x328 - 0x88];               // 0x88
    CRITICAL_SECTION lock;                  // 0x328
};

struct Key_141123A50
{
    char pad00[0x18];                       // 0x00
    unsigned int nId;                       // 0x18
};

// Under the registry lock, reports whether an entry with the key's id is registered.
// 0x0000000141123A50
bool sub_0000000141123A50(Registry_141123A50* pRegistry, const Key_141123A50* pKey)
{
    EnterCriticalSection(&pRegistry->lock);
    Entry_141123A50* pEntry = pRegistry->pEntries;
    Entry_141123A50* pEnd = pRegistry->pEntries + pRegistry->nCount;
    for (; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nId == pKey->nId)
            break;
    }
    bool bFound = pEntry != pRegistry->pEntries + pRegistry->nCount;
    LeaveCriticalSection(&pRegistry->lock);
    return bFound;
}

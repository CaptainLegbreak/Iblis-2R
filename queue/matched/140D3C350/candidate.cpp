struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct Owner_140D3C350;
void sub_0000000140D3C6B0(Owner_140D3C350* pOwner);   // 0x0000000140D3C6B0

extern void* g_0000000141D23B78;   // 0x0000000141D23B78

struct SharedLockGuard_140D3C350
{
    _RTL_SRWLOCK* pLock;
    explicit SharedLockGuard_140D3C350(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockShared(pLock); }
    ~SharedLockGuard_140D3C350() { ReleaseSRWLockShared(pLock); }
};

struct Entry_140D3C350
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
    char pad10[0x18];
};

struct Catalog_140D3C350
{
    char pad000000[0x508198];
    volatile int nState;                // 0x508198
    char pad50819C[0x508270 - 0x50819C];
    void* pLock;                        // 0x508270
    Entry_140D3C350* pEntries;          // 0x508278
    unsigned long long nEntries;        // 0x508280
};

struct Owner_140D3C350
{
    char pad000[0x1A8];
    unsigned long long nIndex;          // 0x1A8
};

inline bool Copy_140D3C350(Catalog_140D3C350* pCatalog, unsigned long long nIndex)
{
    SharedLockGuard_140D3C350 tGuard(reinterpret_cast<_RTL_SRWLOCK*>(&pCatalog->pLock));
    if (pCatalog->nState != 4 || nIndex >= pCatalog->nEntries)
        return false;
    Entry_140D3C350* pEntry = &pCatalog->pEntries[nIndex];
    ((String_140035890*)(((char*)&g_0000000141D23B78)))->assign(pEntry->pText, pEntry->nLength);
    return true;
}

// Copies the name of the owner's catalog entry into the shared string once the catalog is ready, then refreshes.
// 0x0000000140D3C350
void sub_0000000140D3C350(Owner_140D3C350* pOwner)
{
    unsigned long long nIndex = pOwner->nIndex;
    struct { Catalog_140D3C350* v; } pCatalogHeld;   // non-original: a one-member struct decides the register
    pCatalogHeld.v = *reinterpret_cast<Catalog_140D3C350**>(reinterpret_cast<char*>(sub_0000000140C062C0()) + 0x508590);
    if (!pCatalogHeld.v)
        return;
    if (Copy_140D3C350(pCatalogHeld.v, nIndex))
        sub_0000000140D3C6B0(pOwner);
}

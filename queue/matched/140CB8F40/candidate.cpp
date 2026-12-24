struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Owner_140CB8F40;
void sub_0000000140CB92A0(Owner_140CB8F40* pOwner);   // 0x0000000140CB92A0

extern void* g_0000000141C34958;   // 0x0000000141C34958

struct SharedLockGuard_140CB8F40
{
    _RTL_SRWLOCK* pLock;
    explicit SharedLockGuard_140CB8F40(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockShared(pLock); }
    ~SharedLockGuard_140CB8F40() { ReleaseSRWLockShared(pLock); }
};

struct Entry_140CB8F40
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
    char pad10[0x18];
};

struct Catalog_140CB8F40
{
    char pad000000[0x508198];
    volatile int nState;                // 0x508198
    char pad50819C[0x508270 - 0x50819C];
    void* pLock;                        // 0x508270
    Entry_140CB8F40* pEntries;          // 0x508278
    unsigned long long nEntries;        // 0x508280
};

struct Owner_140CB8F40
{
    char pad000[0x1A8];
    unsigned long long nIndex;          // 0x1A8
};

inline bool Copy_140CB8F40(Catalog_140CB8F40* pCatalog, unsigned long long nIndex)
{
    SharedLockGuard_140CB8F40 tGuard(reinterpret_cast<_RTL_SRWLOCK*>(&pCatalog->pLock));
    if (pCatalog->nState != 4 || nIndex >= pCatalog->nEntries)
        return false;
    Entry_140CB8F40* pEntry = &pCatalog->pEntries[nIndex];
    ((String_1400357E0*)(((char*)&g_0000000141C34958)))->assign(pEntry->pText, pEntry->nLength);
    return true;
}

// Copies the name of the owner's catalog entry into the shared string once the catalog is ready, then refreshes.
// 0x0000000140CB8F40
void sub_0000000140CB8F40(Owner_140CB8F40* pOwner)
{
    unsigned long long nIndex = pOwner->nIndex;
    struct { Catalog_140CB8F40* v; } pCatalogHeld;   // non-original: a one-member struct decides the register
    pCatalogHeld.v = *reinterpret_cast<Catalog_140CB8F40**>(reinterpret_cast<char*>(sub_0000000140B8B7B0()) + 0x508590);
    if (!pCatalogHeld.v)
        return;
    if (Copy_140CB8F40(pCatalogHeld.v, nIndex))
        sub_0000000140CB92A0(pOwner);
}

#include <atomic>
// Finds the value stored under one type's key (the global below) in a power-of-two bucketed hash map keyed by a
// 64-bit id, hashed with MurmurHash3's fmix64. The key is taken to be present: running off the chain is not handled.
struct HashNode_140C0FDC0
{
    HashNode_140C0FDC0* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

struct HashMap_140C0FDC0
{
    char aUnknown00[0x38];
    unsigned long long nBuckets;            // 0x38
    HashNode_140C0FDC0** ppBuckets;         // 0x40
};

extern unsigned long long g_000000014199BD18;   // 0x000000014199BD18

inline unsigned long long HashKey_140C0FDC0(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

// 0x0000000140C0FDC0
static __declspec(noinline) void* sub_0000000140C0FDC0(const HashMap_140C0FDC0* pMap)
{
    const unsigned long long nKey = g_000000014199BD18;
    HashNode_140C0FDC0* pNode = pMap->ppBuckets[HashKey_140C0FDC0(nKey) & (pMap->nBuckets - 1)];
    while (pNode)
    {
        if (nKey == pNode->nKey)
            return pNode->pValue;
        pNode = pNode->pNext;
    }
    __assume(0);
}

char* sub_0000000140C062C0();   // 0x0000000140C062C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

extern void* Identity_default_instance_;   // 0x0000000141E0F938

struct Session_140C04A40
{
    char pad000[0x120];
    bool bOpen;          // 0x120
    char pad121[7];
    bool bPending;       // 0x128
    bool bFlag129;       // 0x129
    bool bFlag12A;       // 0x12A
    char pad12B;
    int nCount;          // 0x12C
    bool bFlag130;       // 0x130
};

struct Object_14008B440;
void sub_000000014008B440(Object_14008B440* pSession);   // 0x000000014008B440
void sub_0000000140C42D80(void* pTarget, void* pMessage);   // 0x0000000140C42D80

inline void* GetMessage(char* pManager)
{
    void* pMessage = *(void**)(pManager + 0x50B4D0);
    return pMessage ? pMessage : *(void**)((char*)Identity_default_instance_ + 0x20);
}
// Ends the current session: unless one is pending, sends the closing message to the connected client first; then
// closes the session and clears its state.
// 0x0000000140C04A40
void sub_0000000140C04A40()
{
    Session_140C04A40* pSession = (Session_140C04A40*)(sub_0000000140C062C0() + 0x5162F0);
    if (pSession->bPending)
    {
        pSession->bPending = false;
        pSession->bFlag129 = false;
    }
    else
    {
        char* pManager = sub_0000000140C062C0();
        char* pClient = *(char**)(pManager + 0x50B4A8);
        // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5,
        // and at 0x140C37D25 and 0x140C387FF).
        if (pClient && ((std::atomic<int>*)(pClient + 0x50819C))->load() == 1)
        {
            void* pTarget = sub_0000000140C0FDC0(*(HashMap_140C0FDC0**)(pManager + 0x50B4A8));
            void* pMessage = GetMessage(pManager);
            sub_0000000140C42D80(pTarget, pMessage);
        }
    }
    if (pSession->bOpen)
        sub_000000014008B440((Object_14008B440*)pSession);
    pSession->bOpen = false;
    pSession->bFlag129 = false;
    pSession->bFlag12A = false;
    pSession->nCount = 0;
    pSession->bFlag130 = false;
    pSession->bPending = false;
}

#include <atomic>
// Finds the value stored under one type's key (the global below) in a power-of-two bucketed hash map keyed by a
// 64-bit id, hashed with MurmurHash3's fmix64. The key is taken to be present: running off the chain is not handled.
struct HashNode_140B95100
{
    HashNode_140B95100* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

struct HashMap_140B95100
{
    char aUnknown00[0x38];
    unsigned long long nBuckets;            // 0x38
    HashNode_140B95100** ppBuckets;         // 0x40
};

extern unsigned long long g_00000001418ACEC8;   // 0x00000001418ACEC8

inline unsigned long long HashKey_140B95100(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

// 0x0000000140B95100
static __declspec(noinline) void* sub_0000000140B95100(const HashMap_140B95100* pMap)
{
    const unsigned long long nKey = g_00000001418ACEC8;
    HashNode_140B95100* pNode = pMap->ppBuckets[HashKey_140B95100(nKey) & (pMap->nBuckets - 1)];
    while (pNode)
    {
        if (nKey == pNode->nKey)
            return pNode->pValue;
        pNode = pNode->pNext;
    }
    __assume(0);
}

char* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

extern void* Identity_default_instance_;   // 0x0000000141D20718

struct Session_140B89FC0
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

struct Object_140481200;
void sub_0000000140481200(Object_140481200* pSession);   // 0x0000000140481200
void sub_0000000140BC7950(void* pTarget, void* pMessage);   // 0x0000000140BC7950

inline void* GetMessage(char* pManager)
{
    void* pMessage = *(void**)(pManager + 0x50B4D0);
    return pMessage ? pMessage : *(void**)((char*)Identity_default_instance_ + 0x20);
}
// Ends the current session: unless one is pending, sends the closing message to the connected client first; then
// closes the session and clears its state.
// 0x0000000140B89FC0
void sub_0000000140B89FC0()
{
    Session_140B89FC0* pSession = (Session_140B89FC0*)(sub_0000000140B8B7B0() + 0x5162F0);
    if (pSession->bPending)
    {
        pSession->bPending = false;
        pSession->bFlag129 = false;
    }
    else
    {
        char* pManager = sub_0000000140B8B7B0();
        char* pClient = *(char**)(pManager + 0x50B4A8);
        // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5,
        // and at 0x140C37D25 and 0x140C387FF).
        if (pClient && ((std::atomic<int>*)(pClient + 0x50819C))->load() == 1)
        {
            void* pTarget = sub_0000000140B95100(*(HashMap_140B95100**)(pManager + 0x50B4A8));
            void* pMessage = GetMessage(pManager);
            sub_0000000140BC7950(pTarget, pMessage);
        }
    }
    if (pSession->bOpen)
        sub_0000000140481200((Object_140481200*)pSession);
    pSession->bOpen = false;
    pSession->bFlag129 = false;
    pSession->bFlag12A = false;
    pSession->nCount = 0;
    pSession->bFlag130 = false;
    pSession->bPending = false;
}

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

extern void* Identity_default_instance_;   // 0x0000000141E0F938
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Name_140C00E40
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void sub_0000000140C41550(void* pRequests, void* pService, void* pTarget, const Name_140C00E40* pName, void* pArg2, int nArg3, bool bArg4, unsigned short nArg5, bool bArg6, bool bArg7, void* pArg8);   // 0x0000000140C41550

struct Session_140C00E40
{
    HashMap_140C0FDC0 tServices;            // 0x00
    char pad48[0xF0 - 0x48];
    char aRequests[0x50819C - 0xF0];        // 0xF0
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct Manager_140C00E40
{
    char pad000000[0x50B4A8];
    Session_140C00E40* pSession;            // 0x50B4A8
    char pad50B4B0[0x50B4D0 - 0x50B4B0];
    void* pTarget;                          // 0x50B4D0
};

// The manager's target, or the default instance's when it has none.
inline void* GetTarget(const Manager_140C00E40* pManager)
{
    void* pTarget = pManager->pTarget;
    return pTarget ? pTarget : *(void**)((char*)Identity_default_instance_ + 0x20);
}

// When the manager's session is active (state 1) and the name isn't empty, hands the request on with the session's
// current service and the manager's target.
// 0x0000000140C00E40
void sub_0000000140C00E40(const Name_140C00E40* pName, void* pArg2, int nArg3, bool bArg4, unsigned short nArg5, bool bArg6, bool bArg7, void* pArg8)
{
    Manager_140C00E40* pManager = (Manager_140C00E40*)sub_0000000140C062C0();
    if (pManager->pSession && pManager->pSession->nState.load() - 1 == 0 && pName->nSize)
    {
        Session_140C00E40* pSession = pManager->pSession;
        void* pService = sub_0000000140C0FDC0(&pSession->tServices);
        void* pTarget = GetTarget(pManager);
        sub_0000000140C41550(pSession->aRequests, pService, pTarget, pName, pArg2, nArg3, bArg4, nArg5, bArg6, bArg7, pArg8);
    }
}

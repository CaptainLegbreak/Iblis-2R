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

extern void* Identity_default_instance_;   // 0x0000000141D20718
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Name_140B86250
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void sub_0000000140BC6120(void* pRequests, void* pService, void* pTarget, const Name_140B86250* pName, void* pArg2, int nArg3, bool bArg4, unsigned short nArg5, bool bArg6, bool bArg7, void* pArg8);   // 0x0000000140BC6120

struct Session_140B86250
{
    HashMap_140B95100 tServices;            // 0x00
    char pad48[0xF0 - 0x48];
    char aRequests[0x50819C - 0xF0];        // 0xF0
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct Manager_140B86250
{
    char pad000000[0x50B4A8];
    Session_140B86250* pSession;            // 0x50B4A8
    char pad50B4B0[0x50B4D0 - 0x50B4B0];
    void* pTarget;                          // 0x50B4D0
};

// The manager's target, or the default instance's when it has none.
inline void* GetTarget(const Manager_140B86250* pManager)
{
    void* pTarget = pManager->pTarget;
    return pTarget ? pTarget : *(void**)((char*)Identity_default_instance_ + 0x20);
}

// When the manager's session is active (state 1) and the name isn't empty, hands the request on with the session's
// current service and the manager's target.
// 0x0000000140B86250
void sub_0000000140B86250(const Name_140B86250* pName, void* pArg2, int nArg3, bool bArg4, unsigned short nArg5, bool bArg6, bool bArg7, void* pArg8)
{
    Manager_140B86250* pManager = (Manager_140B86250*)sub_0000000140B8B7B0();
    if (pManager->pSession && pManager->pSession->nState.load() - 1 == 0 && pName->nSize)
    {
        Session_140B86250* pSession = pManager->pSession;
        void* pService = sub_0000000140B95100(&pSession->tServices);
        void* pTarget = GetTarget(pManager);
        sub_0000000140BC6120(pSession->aRequests, pService, pTarget, pName, pArg2, nArg3, bArg4, nArg5, bArg6, bArg7, pArg8);
    }
}

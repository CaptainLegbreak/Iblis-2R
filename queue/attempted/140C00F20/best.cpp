// A hash map node: next in bucket, key, value.
struct Node_140C0FDC0
{
    Node_140C0FDC0* pNext;          // 0x00
    unsigned long long nKey;        // 0x08
    void* pValue;                   // 0x10
};

// The session a manager drives: a hash map of handlers (power-of-two bucket count) and its state.
struct Session_140C00F20
{
    char pad00[0x38];
    unsigned long long nBuckets;            // 0x38
    Node_140C0FDC0** ppBuckets;             // 0x40
    char pad48[0x50819C - 0x48];
    int nState;                             // 0x50819C
};

struct Manager_140C00F20
{
    char pad00[0x50B4A8];
    Session_140C00F20* pSession;            // 0x50B4A8
    char pad50B4B0[0x50B4D0 - 0x50B4B0];
    void* pTarget;                          // 0x50B4D0
};

struct DefaultSource_140C00F20
{
    char pad00[0x20];
    void* pTarget;                          // 0x20
};

extern unsigned long long g_000000014199BD18;   // 0x000000014199BD18
extern DefaultSource_140C00F20* g_0000000141E0F938;   // 0x0000000141E0F938

Manager_140C00F20* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140C42880(void* pHandler, void* pTarget, void* pArg);   // 0x0000000140C42880

// Finds the handler registered under the current key (MurmurHash3 finalizer bucket, then a chain walk; the key is
// always present).
// 0x0000000140C0FDC0
static __declspec(noinline) void* sub_0000000140C0FDC0(Session_140C00F20* pSession, int nState)
{
    unsigned long long nKey = g_000000014199BD18;
    unsigned long long h = nKey;
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33;
    h *= 0xc4ceb9fe1a85ec53ULL;
    h ^= h >> 33;
    Node_140C0FDC0* pNode = pSession->ppBuckets[h & (pSession->nBuckets - 1)];
    while (nKey != pNode->nKey)
        pNode = pNode->pNext;
    return pNode->pValue;
}

// When the manager's session is active (state 1), passes pArg to the session's current handler with the manager's
// target (or the default source's).
// 0x0000000140C00F20
void sub_0000000140C00F20(void* pArg)
{
    Manager_140C00F20* pManager = sub_0000000140C062C0();
    if (pManager->pSession && pManager->pSession->nState == 1)
    {
        void* pHandler = sub_0000000140C0FDC0(pManager->pSession, pManager->pSession->nState);
        void* pTarget = pManager->pTarget;
        if (!pTarget)
            pTarget = g_0000000141E0F938->pTarget;
        sub_0000000140C42880(pHandler, pTarget, pArg);
    }
}

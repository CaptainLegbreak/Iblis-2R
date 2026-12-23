#include <atomic>

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

// A power-of-two bucketed hash map keyed by a 64-bit id, hashed with MurmurHash3's fmix64.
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

struct Message_141E0F938;
struct Settings_140C00E40
{
    char aPad00[0x20];
    Message_141E0F938* pMessage;            // 0x20
};
extern Settings_140C00E40* g_0000000141E0F938;   // 0x0000000141E0F938

struct Client_140C00E40
{
    char aPad00[0xF0];
    char tSession[0x50819C - 0xF0];         // 0xF0
    std::atomic<int> nState;                      // 0x50819C
};

struct Services_140C00E40
{
    char aPad00[0x50B4A8];
    Client_140C00E40* pClient;              // 0x50B4A8
    char aPad50B4B0[0x50B4D0 - 0x50B4B0];
    Message_141E0F938* pSettings;           // 0x50B4D0

    const Message_141E0F938* GetSettings() const { return pSettings ? pSettings : g_0000000141E0F938->pMessage; }
    bool IsReady() const { return pClient && pClient->nState.load(std::memory_order_acquire) == 1; }
};

struct Text_140C00E40
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

void sub_0000000140C41550(void* pSession, void* pComponent, const Message_141E0F938* pSettings, const Text_140C00E40* pName, const void* pData, int nKind,
    bool bFirst, unsigned short nPort, bool bSecond, bool bThird, void* pContext);   // 0x0000000140C41550

// Passes a request on to the session when the client is ready and the request has a name.
// 0x0000000140C00E40
void sub_0000000140C00E40(const Text_140C00E40* pName, const void* pData, int nKind, bool bFirst, unsigned short nPort, bool bSecond, bool bThird, void* pContext)
{
    Services_140C00E40* pServices = (Services_140C00E40*)sub_0000000140C062C0();
    if (!pServices->IsReady() || !pName->nSize)
        return;
    Client_140C00E40* pClient = pServices->pClient;
    void* pComponent = sub_0000000140C0FDC0((const HashMap_140C0FDC0*)pClient);
    sub_0000000140C41550(pClient->tSession, pComponent, pServices->GetSettings(), pName, pData, nKind, bFirst, nPort, bSecond, bThird, pContext);
}

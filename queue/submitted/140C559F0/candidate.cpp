struct Key_140C559F0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08

    Key_140C559F0(void* a, void* b) : p00(a), p08(b) {}
};
struct Registry_140C46540;
bool sub_0000000140C46540(Registry_140C46540* pRegistry, const Key_140C559F0* pKey, void* pArg);   // 0x0000000140C46540
struct Owner_1115D70;
bool sub_0000000141115D70(Owner_1115D70* p, void* arg);   // 0x0000000141115D70
extern unsigned long long g_000000014199EB28;   // 0x000000014199EB28

struct Node_140C559F0
{
    Node_140C559F0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Owner_1115D70* pValue;                  // 0x10
};

struct Map_140C559F0
{
    unsigned long long nBuckets;            // 0x00
    Node_140C559F0** pBuckets;              // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    // The key is known to be in the map.
    Owner_1115D70* Get(unsigned long long nKey) const
    {
        Node_140C559F0* pNode = pBuckets[(nBuckets - 1) & Hash(nKey)];
        while (pNode)
        {
            if (nKey == pNode->nKey)
                return pNode->pValue;
            pNode = pNode->pNext;
        }
        __assume(0);
    }
};

struct Client_140C559F0
{
    char pad00[0x38];
    Map_140C559F0 tMap;                     // 0x38
    char pad48[0xF0 - 0x48];
    char aRegistry[1];                      // 0xF0
};

struct Object_140C559F0
{
    Client_140C559F0* pClient;              // 0x00
};

// Passes the argument on to the client's one handler when the client knows the key.
// 0x0000000140C559F0
bool sub_0000000140C559F0(Object_140C559F0* pThis, const Key_140C559F0* pKey, void* pArg)
{
    bool bDone = false;
    if (pThis->pClient)
    {
        Key_140C559F0 tKey(pKey->p00, pKey->p08);
        if (sub_0000000140C46540((Registry_140C46540*)pThis->pClient->aRegistry, &tKey, pArg))
        {
            if (sub_0000000141115D70(pThis->pClient->tMap.Get(g_000000014199EB28), pArg))
                bDone = true;
        }
    }
    return bDone;
}

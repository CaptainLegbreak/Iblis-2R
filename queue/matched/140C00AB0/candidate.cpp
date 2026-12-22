extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Registry_140C062C0;
// non-original: restrict, for what link-time code generation knew: the message on the stack never overlaps the registry
__declspec(restrict) Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Owner_1115D70;
bool sub_0000000141115D70(Owner_1115D70* p, void* arg);   // 0x0000000141115D70
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern unsigned long long g_000000014199EB28;   // 0x000000014199EB28

struct Metadata_140C00AB0
{
    void* pFields;
    ~Metadata_140C00AB0()
    {
        sub_0000000140A7CCF0(this);
    }
};

struct Message_140C00AB0
{
    const void* pVtbl;                          // 0x00
    Metadata_140C00AB0 internal_metadata;       // 0x08
    unsigned int has_bits[1];                   // 0x10
    int nCachedSize;                            // 0x14
    int nValue;                                 // 0x18
    unsigned char pad_1C[4];                    // 0x1C

    Message_140C00AB0()
    {
        pVtbl = g_00000001417CBD98;
        internal_metadata.pFields = 0;
        nCachedSize = 0;
        nValue = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    ~Message_140C00AB0()
    {
        pVtbl = g_00000001417CBD98;
    }
    void set_value(int n)
    {
        has_bits[0] |= 1;
        nValue = n;
    }
};

struct Node_140C00AB0
{
    Node_140C00AB0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Owner_1115D70* pValue;                      // 0x10
};

struct Map_140C00AB0
{
    char pad00[0x38];
    unsigned long long nBuckets;                // 0x38
    Node_140C00AB0** pBuckets;                  // 0x40

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Owner_1115D70* Get(unsigned long long nKey) const
    {
        Node_140C00AB0* pNode = pBuckets[(nBuckets - 1) & Hash(nKey)];
        for (; pNode; pNode = pNode->pNext)
        {
            if (nKey == pNode->nKey)
                return pNode->pValue;
        }
        __assume(0);                            // the service is always registered
    }
};

// Sends a one-field message carrying nValue to the service registered under its type id and returns its answer.
// 0x0000000140C00AB0
bool sub_0000000140C00AB0(long long nValue)
{
    char* pRegistry = reinterpret_cast<char*>(sub_0000000140C062C0());
    unsigned long long nKey = g_000000014199EB28;
    Message_140C00AB0 tMessage;
    Map_140C00AB0* pMap = *reinterpret_cast<Map_140C00AB0**>(pRegistry + 0x5089B0);
    tMessage.set_value(static_cast<int>(nValue));
    return sub_0000000141115D70(pMap->Get(nKey), &tMessage);
}

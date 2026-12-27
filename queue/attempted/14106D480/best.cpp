using U64 = unsigned long long;
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

extern void* g_00000001416E5810[];   // 0x00000001416E5810
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Metadata_14106D480
{
    void* pFields;
    Metadata_14106D480() : pFields(nullptr) {}
    ~Metadata_14106D480() { sub_0000000140A02FE0(this); }
};

// A generated protobuf message with two 64-bit fields, used as a map key.
struct Message_0000000141141380
{
    const void* pVtbl;                      // 0x00
    Metadata_14106D480 tMetadata;           // 0x08
    unsigned int has_bits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long f_18;                // 0x18
    unsigned long long f_20;                // 0x20

    Message_0000000141141380(const Message_0000000141141380& from) : pVtbl(g_00000001416E5810), has_bits(), nCachedSize(0), f_18(0), f_20(0)
    {
        MergeFrom(from);
    }
    ~Message_0000000141141380()
    {
        *(const void* volatile*)&pVtbl = g_00000001416E5810;
    }
    void MergeFrom(const Message_0000000141141380& from);   // 0x0000000141141380
};

struct MessageBase_14106D480
{
    const void* pVtbl;
};

struct Node_14106D480
{
    Node_14106D480* pNext;                  // 0x00
    Message_0000000141141380 tKey;          // 0x08
    Message_0000000141141380 tValue;        // 0x30
};

struct Map_14106D480
{
    char aUnknown00[0x28];
    U64 nBucketCount;                       // 0x28
    Node_14106D480** ppBuckets;             // 0x30
    U64 nSize;                              // 0x38
};

inline U64 Mix_14106D480(U64 k)
{
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

inline void Combine_14106D480(U64& nSeed, U64 nValue)
{
    nSeed ^= nValue + 0x9E3779B9 + (nSeed << 6) + (nSeed >> 2);
}

// Removes the entry for the given id from the map, if there is one.
// 0x000000014106D480
void sub_000000014106D480(Map_14106D480* pMap, const Message_0000000141141380& tId)
{
    Message_0000000141141380 tKey(tId);
    Node_14106D480** ppBuckets = pMap->ppBuckets;
    if (ppBuckets)
    {
        U64 nHash = 0;
        Combine_14106D480(nHash, Mix_14106D480(tKey.f_18));
        Combine_14106D480(nHash, Mix_14106D480(tKey.f_20));
        Node_14106D480** ppLink = &ppBuckets[nHash & (pMap->nBucketCount - 1)];
        Node_14106D480* pCur = *ppLink;
        Node_14106D480* pNode = pCur;
        if (pCur)
        {
            do
            {
                if (tKey.f_18 == pCur->tKey.f_18 && tKey.f_20 == pCur->tKey.f_20)
                {
                    pNode = *ppLink;
                    break;
                }
                pNode = pCur->pNext;
                ppLink = &pCur->pNext;
                pCur = *ppLink;
            } while (pCur);
        }
        // non-original: a use that leaves no code; it only weighs the values for the register allocator
        { bool q_ = false; if (tKey.f_20) q_ = (pMap) != 0; if (q_) { for (int nOnce = 1; nOnce; --nOnce) {} } }
        // non-original: a use that leaves no code; it only weighs the value for the register allocator
        if (ppBuckets) { for (int nOnce = 1; nOnce; --nOnce) {} }
        if (pNode)
        {
            Node_14106D480* pNext = pNode->pNext;
            pNode->tValue.~Message_0000000141141380();
            *(const void* volatile*)&pNode->tValue.pVtbl = g_000000014167F0C8;
            pNode->tKey.~Message_0000000141141380();
            *(const void* volatile*)&pNode->tKey.pVtbl = g_000000014167F0C8;
            sub_0000000140B3AC60()->Free(pNode);
            *ppLink = pNext;
            --pMap->nSize;
        }
    }
}

using U64 = unsigned long long;
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

extern void* g_00000001417D2E00[];   // 0x00000001417D2E00
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Metadata_1410F1760
{
    void* pFields;
    Metadata_1410F1760() : pFields(nullptr) {}
    ~Metadata_1410F1760() { sub_0000000140A7CCF0(this); }
};

// A generated protobuf message with two 64-bit fields, used as a map key.
struct Message_00000001411C5AE0
{
    const void* pVtbl;                      // 0x00
    Metadata_1410F1760 tMetadata;           // 0x08
    unsigned int has_bits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long f_18;                // 0x18
    unsigned long long f_20;                // 0x20

    Message_00000001411C5AE0(const Message_00000001411C5AE0& from) : pVtbl(g_00000001417D2E00), has_bits(), nCachedSize(0), f_18(0), f_20(0)
    {
        MergeFrom(from);
    }
    ~Message_00000001411C5AE0()
    {
        *(const void* volatile*)&pVtbl = g_00000001417D2E00;
    }
    void MergeFrom(const Message_00000001411C5AE0& from);   // 0x00000001411C5AE0
};

struct MessageBase_1410F1760
{
    const void* pVtbl;
};

struct Node_1410F1760
{
    Node_1410F1760* pNext;                  // 0x00
    Message_00000001411C5AE0 tKey;          // 0x08
    Message_00000001411C5AE0 tValue;        // 0x30
};

struct Map_1410F1760
{
    char aUnknown00[0x28];
    U64 nBucketCount;                       // 0x28
    Node_1410F1760** ppBuckets;             // 0x30
    U64 nSize;                              // 0x38
};

inline U64 Mix_1410F1760(U64 k)
{
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

inline void Combine_1410F1760(U64& nSeed, U64 nValue)
{
    nSeed ^= nValue + 0x9E3779B9 + (nSeed << 6) + (nSeed >> 2);
}

// Removes the entry for the given id from the map, if there is one.
// 0x00000001410F1760
void sub_00000001410F1760(Map_1410F1760* pMap, const Message_00000001411C5AE0& tId)
{
    Message_00000001411C5AE0 tKey(tId);
    Node_1410F1760** ppBuckets = pMap->ppBuckets;
    if (ppBuckets)
    {
        U64 nHash = 0;
        Combine_1410F1760(nHash, Mix_1410F1760(tKey.f_18));
        Combine_1410F1760(nHash, Mix_1410F1760(tKey.f_20));
        Node_1410F1760** ppLink = &ppBuckets[nHash & (pMap->nBucketCount - 1)];
        Node_1410F1760* pCur = *ppLink;
        Node_1410F1760* pNode = pCur;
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
            Node_1410F1760* pNext = pNode->pNext;
            pNode->tValue.~Message_00000001411C5AE0();
            *(const void* volatile*)&pNode->tValue.pVtbl = g_000000014176C5F0;
            pNode->tKey.~Message_00000001411C5AE0();
            *(const void* volatile*)&pNode->tKey.pVtbl = g_000000014176C5F0;
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --pMap->nSize;
        }
    }
}

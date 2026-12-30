
// 0x1407762A0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_1407762A0 {
// MurmurHash3_x64_128 (Austin Appleby's reference code, public domain), returning the low 32 bits of the first half.

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

inline uint64_t ROTL64(uint64_t x, int r)
{
    return (x << r) | (x >> (64 - r));
}

inline uint64_t getblock64(const uint64_t* p, int i)
{
    return p[i];
}

inline uint64_t fmix64(uint64_t k)
{
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdull;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ull;
    k ^= k >> 33;
    return k;
}

// 0x00000001407762A0
static __declspec(noinline) uint32_t sub_00000001407762A0(const void* key, uint32_t len, uint32_t seed)
{
    const uint8_t* data = (const uint8_t*)key;
    const int nblocks = len / 16;

    uint64_t h1 = seed;
    uint64_t h2 = seed;

    const uint64_t c1 = 0x87c37b91114253d5ull;
    const uint64_t c2 = 0x4cf5ad432745937full;

    const uint64_t* blocks = (const uint64_t*)(data);

    for (int i = 0; i < nblocks; i++)
    {
        uint64_t k1 = getblock64(blocks, i * 2 + 0);
        uint64_t k2 = getblock64(blocks, i * 2 + 1);

        k1 *= c1; k1 = ROTL64(k1, 31); k1 *= c2; h1 ^= k1;

        h1 = ROTL64(h1, 27); h1 += h2; h1 = h1 * 5 + 0x52dce729;

        k2 *= c2; k2 = ROTL64(k2, 33); k2 *= c1; h2 ^= k2;

        h2 = ROTL64(h2, 31); h2 += h1; h2 = h2 * 5 + 0x38495ab5;
    }

    const uint8_t* tail = (const uint8_t*)(data + nblocks * 16);

    uint64_t k1 = 0;
    uint64_t k2 = 0;

    switch (len & 15)
    {
    case 15: k2 ^= ((uint64_t)tail[14]) << 48;
    case 14: k2 ^= ((uint64_t)tail[13]) << 40;
    case 13: k2 ^= ((uint64_t)tail[12]) << 32;
    case 12: k2 ^= ((uint64_t)tail[11]) << 24;
    case 11: k2 ^= ((uint64_t)tail[10]) << 16;
    case 10: k2 ^= ((uint64_t)tail[9]) << 8;
    case 9: k2 ^= ((uint64_t)tail[8]) << 0;
        k2 *= c2; k2 = ROTL64(k2, 33); k2 *= c1; h2 ^= k2;

    case 8: k1 ^= ((uint64_t)tail[7]) << 56;
    case 7: k1 ^= ((uint64_t)tail[6]) << 48;
    case 6: k1 ^= ((uint64_t)tail[5]) << 40;
    case 5: k1 ^= ((uint64_t)tail[4]) << 32;
    case 4: k1 ^= ((uint64_t)tail[3]) << 24;
    case 3: k1 ^= ((uint64_t)tail[2]) << 16;
    case 2: k1 ^= ((uint64_t)tail[1]) << 8;
    case 1: k1 ^= ((uint64_t)tail[0]) << 0;
        k1 *= c1; k1 = ROTL64(k1, 31); k1 *= c2; h1 ^= k1;
    };

    h1 ^= len; h2 ^= len;

    h1 += h2;
    h2 += h1;

    h1 = fmix64(h1);
    h2 = fmix64(h2);

    // the reference ends with h1 += h2; h2 += h1; this build returns the low 32 bits of that first half
    return (uint32_t)(h2 + h1);
}
}
// Looks a name up in a locked hash map and returns a new reference to its shared value (null when the name is empty
// or unknown).
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Shared_00000001405A5060;
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
__forceinline unsigned int call_1407762A0(const void* a0, unsigned int a1, unsigned int a2) { return (unsigned int)callee_1407762A0::sub_00000001407762A0(a0, a1, a2); }

struct Key_140796400
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};
bool sub_0000000140774F60(void* pName, void* pKey);   // 0x0000000140774F60
// iblis: differs this unit passes the two texts as plain addresses

struct Node_140796400
{
    unsigned char pad00[0x10];
    Node_140796400* pNext;                  // 0x10
    unsigned char pad18[0x8];
    unsigned char tKey[0x8];                // 0x20
    unsigned int nHash;                     // 0x28
    unsigned int nPad2C;
    Shared_00000001405A5060* pValue;        // 0x30
};
struct Map_140796400
{
    unsigned char pad00[0x10];
    unsigned int nBuckets;                  // 0x10
    unsigned int nPad14;
    Node_140796400** ppBuckets;             // 0x18
    unsigned char pad20[0x8];
    CRITICAL_SECTION* pLockStart[1];        // 0x28 (the lock lives here)

    SharedRef_00000001405A5060* Find(SharedRef_00000001405A5060* pResult, const Key_140796400* pKey);
};

static __forceinline Shared_00000001405A5060** Lookup_140796400(Map_140796400* pMap, const Key_140796400* pKey)
{
    unsigned int nHash = call_1407762A0(pKey->pText, pKey->nLength, pKey->nLength);
    Node_140796400* pFirst = pMap->ppBuckets[nHash & (pMap->nBuckets - 1)];
    Node_140796400*& pNode = pFirst;
    for (; pNode; pNode = pNode->pNext)
        if (pNode->nHash == nHash && sub_0000000140774F60(pNode->tKey, (void*)pKey))
            break;
    return pNode ? &pNode->pValue : nullptr;
}

// 0x0000000140796400
SharedRef_00000001405A5060* Map_140796400::Find(SharedRef_00000001405A5060* pResult, const Key_140796400* pKey)
{
    if (!pKey->nLength)
    {
        pResult->pShared = nullptr;
        return pResult;
    }
    // non-original: a struct of one member; it decides which register the value is kept in.
    struct Kept_pLock
    {
        CRITICAL_SECTION* v;
    };
    Kept_pLock tPLock;
    tPLock.v = (CRITICAL_SECTION*)pLockStart;
    CRITICAL_SECTION*& pLock = tPLock.v;
    SharedRef_00000001405A5060 tFound;
    tFound.pShared = nullptr;
    EnterCriticalSection(pLock);
    Shared_00000001405A5060** ppValue = Lookup_140796400(this, pKey);
    if (ppValue)
    {
        sub_00000001405AD780(&tFound, *ppValue);
        LeaveCriticalSection(pLock);
        pResult->pShared = tFound.pShared;
        return pResult;
    }
    pResult->pShared = nullptr;
    LeaveCriticalSection(pLock);
    return pResult;
}

// Rehashes an open-addressed table of 8-byte entries into a new block sized to the next power of two of the
// request: builds the new table (every slot set to the empty entry), reinserts each used entry with quadratic
// probing on its key hash, and on success swaps the blocks in; the block left over (old on success, new on
// failure) is freed. Returns whether it rehashed.

#include <intrin.h>
#include <new>

typedef void* (*AllocHook_1407FDC20)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
typedef void (*FreeHook_1407FDC20)(void* pMemory, int nFlags);
extern AllocHook_1407FDC20 g_0000000141DE7268;   // 0x0000000141DE7268
extern FreeHook_1407FDC20 g_0000000141DE7278;    // 0x0000000141DE7278
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A copy of the verified key hash, so the compiler knows it writes no memory, as LTCG did.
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

// 0x00000001407E73C0
static __declspec(noinline) uint32_t sub_00000001407E73C0(const void* key, uint32_t len, uint32_t seed)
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

extern int g_0000000141D38140;   // 0x0000000141D38140  the empty marker, also the invalid index

struct Entry_1407FDC20
{
    int nKey;                               // 0x00
    int nState;                             // 0x04  the empty marker when the slot is free
};

extern Entry_1407FDC20 g_0000000141D38290;   // 0x0000000141D38290  the empty entry

inline void* Alloc_1407FDC20(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

inline void Free_1407FDC20(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

inline unsigned int Log2_1407FDC20(unsigned int nValue)
{
    unsigned long nIndex;
    if (!_BitScanReverse(&nIndex, nValue))
        nIndex = 0xFFFFFFFF;
    return nIndex;
}

inline unsigned int NextPowerOfTwo_1407FDC20(unsigned int nValue)
{
    unsigned int nResult = nValue;
    if (nValue & (nValue - 1))
    {
        bool bNonZero = nValue + 1 != 0;
        nResult = (unsigned int)bNonZero << (Log2_1407FDC20(nValue) + 1);
    }
    return nResult;
}

struct Table_1407FDC20
{
    Entry_1407FDC20* pData;                 // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nUsed;                     // 0x0C

    Table_1407FDC20(unsigned int nRequested)
    {
        pData = nullptr;
        nCount = 0;
        nUsed = 0;
        if (nRequested)
        {
            unsigned int nSize = NextPowerOfTwo_1407FDC20(nRequested);
            unsigned long long nBytes = (unsigned long long)nSize * sizeof(Entry_1407FDC20);
            if (nBytes)
            {
                pData = (Entry_1407FDC20*)Alloc_1407FDC20(nBytes, 0x10);
                if (pData)
                {
                    nCount = nSize;
                    for (unsigned long long i = 0; i < nSize; ++i)
                    {
                        Entry_1407FDC20* pEntry = pData + i;
                        if (pEntry)
                            new (pEntry) Entry_1407FDC20(g_0000000141D38290);
                    }
                }
            }
        }
    }

    ~Table_1407FDC20()
    {
        if (pData)
            Free_1407FDC20(pData);
    }

    bool sub_00000001407FDC20(unsigned int nRequested);

    unsigned int Insert(const Entry_1407FDC20& tEntry)
    {
        const unsigned int nMask = nCount - 1;
        unsigned int nIndex = sub_00000001407E73C0(&tEntry, 4, 4) & nMask;
        unsigned int nStep = 0;
        while (pData[nIndex].nState != g_0000000141D38140)
        {
            if (pData[nIndex].nKey == tEntry.nKey)
                return nIndex;
            ++nStep;
            nIndex = (nIndex + nStep) & nMask;
        }
        pData[nIndex] = tEntry;
        ++nUsed;
        return nIndex;
    }
};

// 0x00000001407FDC20
bool Table_1407FDC20::sub_00000001407FDC20(unsigned int nRequested)
{
    Table_1407FDC20* pTable = this;
    Table_1407FDC20 tNew(nRequested);
    if (tNew.nCount < nRequested)
        return false;
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        const Entry_1407FDC20& tEntry = pTable->pData[i];
        if (tEntry.nState == g_0000000141D38140)
            continue;
        if (tNew.Insert(tEntry) == (unsigned int)g_0000000141D38140)
            return false;
    }
    Entry_1407FDC20* pOld = pTable->pData;
    pTable->pData = tNew.pData;
    tNew.pData = pOld;
    pTable->nCount = tNew.nCount;
    pTable->nUsed = tNew.nUsed;
    return true;
}

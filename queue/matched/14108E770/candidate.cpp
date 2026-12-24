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

// 0x00000001407E73C0
__declspec(noinline) uint32_t sub_00000001407E73C0(const void* key, uint32_t len, uint32_t seed)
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
#include <atomic>
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The characters of a shared text, after their count and length. The count is a std::atomic<int>: the original changes it
// with lock inc [p+8] and lock xadd [p+8].
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline const char* Data() const
    {
        const char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(const char* const*)sz;
    }
    __forceinline unsigned int Length() const { return nLength & 0x3FFFFFFF; }
    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct TextBlock_1407E5650;
struct Text_1407E5650
{
    const TextBlock_1407E5650* pBlock;
};
bool sub_00000001407E5650(const Text_1407E5650& tA, const Text_1407E5650& tB);   // 0x00000001407E5650

// A slot: a name and its number, negative while the slot is free.
struct Entry_14108E770
{
    SharedRef_0000000140614050 tKey;        // 0x00
    int nValue;                             // 0x08
    __forceinline Entry_14108E770& operator=(const Entry_14108E770& t)
    {
        sub_000000014061D0E0(&tKey, t.tKey.pShared);
        nValue = t.nValue;
        return *this;
    }
};
struct Index_14108E770
{
    int nIndex;
};
__forceinline const char* Data_14108E770(const Shared_0000000140614050* p)
{
    const char* pText;
    if (p)
    {
        pText = p->aText;
        if (p->nLength < 0)
            pText = *(const char* const*)pText;
    }
    else
        pText = nullptr;
    return pText;
}
__forceinline unsigned int Len_14108E770(const Shared_0000000140614050* p) { return p ? p->nLength & 0x3FFFFFFF : 0; }
struct Table_14108E770
{
    Entry_14108E770* pSlots;                // 0x00
    unsigned int nCapacity;                 // 0x08
    unsigned int nCount;                    // 0x0C
    __forceinline Index_14108E770 Insert(const Entry_14108E770& tEntry)
{
    const unsigned int n = Len_14108E770(tEntry.tKey.pShared);
    const char* sz = Data_14108E770(tEntry.tKey.pShared);
    const unsigned int nMask = nCapacity - 1;
    unsigned int nIndex = sub_00000001407E73C0(sz, n, n) & nMask;
    unsigned int nProbe = 0;
    while (pSlots[nIndex].nValue >= 0)
    {
        if (sub_00000001407E5650((const Text_1407E5650&)tEntry, (const Text_1407E5650&)pSlots[nIndex]))
        {
            Index_14108E770 tIndex = { (int)nIndex };
            return tIndex;
        }
        ++nProbe;
        nIndex = (nIndex + nProbe) & nMask;
    }
    pSlots[nIndex] = tEntry;
    ++nCount;
    Index_14108E770 tIndex = { (int)nIndex };
    return tIndex;
}
    Index_14108E770 sub_000000014108E770(const Entry_14108E770& tEntry);
};
// Puts an entry into the table unless its name is there, and tells where it is.
// 0x000000014108E770
Index_14108E770 Table_14108E770::sub_000000014108E770(const Entry_14108E770& tEntry)
{
    return Insert(tEntry);
}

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

// Finds a text in a table of names that maps to numbers, by open addressing with growing steps.
extern "C" int memcmp(const void*, const void*, unsigned long long);

// The characters of a shared text, after their count and length.
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
struct Text_1407E6080
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline unsigned int Length() const { return pShared ? pShared->nLength & 0x3FFFFFFF : 0; }
    __forceinline const char* Data() const
    {
        const char* x = nullptr;
        if (pShared)
        {
            x = pShared->aText;
            if (pShared->nLength < 0)
                x = *(const char* const*)x;
        }
        return x;
    }
    __forceinline bool Empty2() const
    {
        const char* p = Data();
        return !p || !*p;
    }
    __forceinline bool Empty() const
    {
        const char* p = Data();
        int n = 0;
        if (p && *p)
            n = 1;
        return n == 0;
    }
};
// Characters that need not end in a zero.
struct TextView_1407E6080
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline bool Empty() const { return nLength == 0; }
};

// Tells whether a text holds the characters of a view. A missing text equals an empty view.
// 0x00000001407E6080
__declspec(noinline) bool sub_00000001407E6080(const Text_1407E6080& tText, const TextView_1407E6080& tView)
{
    if (tView.Empty() || tText.Empty())
        return tText.Empty2() == tView.Empty();
    return tText.Length() == tView.nLength && memcmp(tText.Data(), tView.pText, tView.nLength) == 0;
}

struct Entry_1407E7160
{
    Text_1407E6080 tText;                   // 0x00
    void* pOther;                           // 0x08
};
struct Pool_1407E7160
{
    char unk0x00[0x18];
    Entry_1407E7160** ppPages;              // 0x18
    __forceinline Text_1407E6080& Get(unsigned int n) const { return ppPages[n >> 7][n & 0x7F].tText; }
};
struct Table_1407E7160
{
    int* pSlots;                            // 0x00
    int nCapacity;                          // 0x08
};
extern Pool_1407E7160* g_0000000141DE8030;  // 0x0000000141DE8030
extern int g_0000000141D38274;              // 0x0000000141D38274
extern int g_0000000141D38140;              // 0x0000000141D38140
extern int g_0000000141D38270;              // 0x0000000141D38270

__forceinline bool IsUsed_1407E7160(int n) { return n >= 0; }

// Finds the slot, or the number that stands for none.
__forceinline int FindSlot_1407E7160(const Table_1407E7160* pTable, const TextView_1407E6080& tKey)
{
    int nCapacity = pTable->nCapacity;
    if (!nCapacity)
        return g_0000000141D38140;
    unsigned int nMask = nCapacity - 1;
    int nSlot = sub_00000001407E73C0(tKey.pText, tKey.nLength, tKey.nLength) & nMask;
    for (int nProbe = 0;;)
    {
        int nValue = pTable->pSlots[nSlot];
        if (nValue < 0)
        {
            if (nValue != g_0000000141D38274)
                return g_0000000141D38140;
        }
        else if (sub_00000001407E6080(g_0000000141DE8030->Get(nValue), tKey))
            return nSlot;
        ++nProbe;
        nSlot = (nSlot + nProbe) & nMask;
    }
}

// 0x00000001407E7160
int* sub_00000001407E7160(Table_1407E7160* pTable, TextView_1407E6080* pKey)
{
    int nSlot = FindSlot_1407E7160(pTable, *pKey);
    if (nSlot != (int)g_0000000141D38140)
        return &pTable->pSlots[nSlot];
    return &g_0000000141D38270;
}

// MurmurHash3_x64_128 (Austin Appleby's reference code, public domain) with seed 0 and a 64-bit length, returning
// the first half; the tail bytes are mixed in by a helper.

typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;

void sub_0000000140B4D020(uint64_t* pH1, uint64_t* pH2, const uint8_t* tail, uint64_t len);   // 0x0000000140B4D020

inline uint64_t ROTL64(uint64_t x, int r)
{
    return (x << r) | (x >> (64 - r));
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

// 0x000000014005F960
uint64_t sub_000000014005F960(const void* key, uint64_t len)
{
    const uint8_t* data = (const uint8_t*)key;
    const uint64_t nblocks = len / 16;

    uint64_t h1 = 0;
    uint64_t h2 = 0;

    const uint64_t c1 = 0x87c37b91114253d5ull;
    const uint64_t c2 = 0x4cf5ad432745937full;

    const uint64_t* blocks = (const uint64_t*)(data);

    for (uint64_t i = 0; i < nblocks; i++)
    {
        uint64_t k1 = blocks[i * 2 + 0];
        uint64_t k2 = blocks[i * 2 + 1];

        k1 *= c1; k1 = ROTL64(k1, 31); k1 *= c2; h1 ^= k1;

        h1 = ROTL64(h1, 27); h1 += h2; h1 = h1 * 5 + 0x52dce729;

        k2 *= c2; k2 = ROTL64(k2, 33); k2 *= c1; h2 ^= k2;

        h2 = ROTL64(h2, 31); h2 += h1; h2 = h2 * 5 + 0x38495ab5;
    }

    sub_0000000140B4D020(&h1, &h2, data + nblocks * 16, len);

    uint64_t b = h2 ^ len, a = h1 ^ len;
    a = a + b;
    b = a + b;
    a = fmix64(a);
    b = fmix64(b);
    h1 = a + b;
    return h1;
}

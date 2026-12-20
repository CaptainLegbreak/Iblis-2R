// A message's nested pair of ids.
struct Inner_141103B90
{
    char pad00[0x18];                       // 0x00
    unsigned int nFirst;                    // 0x18
    unsigned int nSecond;                   // 0x1C
};

// A message used as a hash key: its nested pair and an id.
struct Key_141103B90
{
    char pad00[0x18];                       // 0x00
    Inner_141103B90* pInner;                // 0x18
    unsigned int nId;                       // 0x20

    const Inner_141103B90& Inner() const;
};

extern Key_141103B90* g_0000000141E0F9B8;   // 0x0000000141E0F9B8
// iblis: differs the message type's default instance, seen here as the key message

// The nested pair, or the default instance's when it is not set.
inline const Inner_141103B90& Key_141103B90::Inner() const
{
    return pInner ? *pInner : *g_0000000141E0F9B8->pInner;
}

inline unsigned long long Mix_141103B90(unsigned long long k)
{
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

inline void Combine_141103B90(unsigned long long& nSeed, unsigned long long nValue)
{
    nSeed ^= nValue + 0x9E3779B9 + (nSeed << 6) + (nSeed >> 2);
}

inline unsigned long long HashInner_141103B90(const Inner_141103B90& tInner)
{
    unsigned long long nSeed = 0;
    Combine_141103B90(nSeed, Mix_141103B90(tInner.nFirst));
    Combine_141103B90(nSeed, Mix_141103B90(tInner.nSecond));
    return nSeed;
}

struct KeyHash_141103B90
{
    unsigned long long operator()(const Key_141103B90& tKey) const;
};

// Hashes the key's id, then its nested pair, combined boost-style.
// 0x0000000141103B90
unsigned long long KeyHash_141103B90::operator()(const Key_141103B90& tKey) const
{
    unsigned long long nSeed = 0;
    Combine_141103B90(nSeed, Mix_141103B90(tKey.nId));
    Combine_141103B90(nSeed, HashInner_141103B90(tKey.Inner()));
    return nSeed;
}

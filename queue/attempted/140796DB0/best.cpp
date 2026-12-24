// Mersenne twister: 624 words of state and the next index.
struct Twister_140797890
{
    unsigned int* pState;       // 0x00
    unsigned int nIndex;        // 0x08
};

Twister_140797890* sub_0000000140797890(Twister_140797890* pThis);   // 0x0000000140797890

extern const char g_0000000141669DA0[];   // 0x0000000141669DA0

// Restarts a twister from nSeed.
inline void Seed_140796DB0(Twister_140797890* pTwister, unsigned int nSeed)
{
    unsigned int* pState = pTwister->pState;
    *pState = nSeed;
    for (unsigned int i = 1; i < 624; ++i)
    {
        unsigned int nPrevious = *pState++;
        *pState = 1812433253 * (nPrevious ^ (nPrevious >> 30)) + i;
    }
    pTwister->nIndex = 624;
}

// A random source: an owner, a descriptor and two twisters seeded from one number.
struct Random_140796DB0
{
    void* pOwner;                           // 0x00
    const void* pDesc;                      // 0x08
    Twister_140797890 tFirst;               // 0x10
    Twister_140797890 tSecond;              // 0x20
};

// 0x0000000140796DB0
Random_140796DB0* sub_0000000140796DB0(Random_140796DB0* pThis, void* pOwner, unsigned int nSeed)
{
    pThis->pOwner = pOwner;
    pThis->pDesc = g_0000000141669DA0;
    sub_0000000140797890(&pThis->tFirst);
    sub_0000000140797890(&pThis->tSecond);
    unsigned int nMixed = ((nSeed << 16) | nSeed) * 1812433253;
    Seed_140796DB0(&pThis->tFirst, nMixed);
    Seed_140796DB0(&pThis->tSecond, nMixed + 17001);
    return pThis;
}

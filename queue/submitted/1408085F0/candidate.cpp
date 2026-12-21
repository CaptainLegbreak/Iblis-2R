// A Mersenne Twister state (624 words) kept on the heap.
struct Twister_1408085F0
{
    unsigned int* pState;                   // 0x00
    unsigned int nIndex;                    // 0x08

    void Seed(unsigned int nSeed)
    {
        unsigned int* mt = pState;
        mt[0] = nSeed;
        for (unsigned int i = 1; i < 624; ++i)
            mt[i] = 1812433253u * (mt[i - 1] ^ (mt[i - 1] >> 30)) + i;
        nIndex = 624;
    }
};

struct Random_1408085F0
{
    void* pUnknown00;                       // 0x00
    Twister_1408085F0 tFirst;               // 0x08
    Twister_1408085F0 tSecond;              // 0x18
};

// Seeds both generators with the same value.
// 0x00000001408085F0
void sub_00000001408085F0(Random_1408085F0* pThis, unsigned int nSeed)
{
    pThis->tFirst.Seed(nSeed);
    pThis->tSecond.Seed(nSeed);
}

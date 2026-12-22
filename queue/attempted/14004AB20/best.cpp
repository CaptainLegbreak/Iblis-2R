using U64=unsigned long long;
struct BlzIntHashNode;
struct BlzIntHashTable{U64 nBucketCount;BlzIntHashNode**ppBuckets;U64 nSize;float fMaxLoadFactor;};

struct Pair_140C35540{int nKey;int nPad;U64 nValue;};
struct Range_140C35540{const Pair_140C35540*pBegin;const Pair_140C35540*pEnd;};
BlzIntHashTable* sub_0000000140C35540(BlzIntHashTable*self,const Range_140C35540*range);   // 0x0000000140C35540

struct InitPair_14004AB20
{
    int nKey;
    U64 nValue;
};

extern BlzIntHashTable g_0000000141E560D0;   // 0x0000000141E560D0
extern U64 g_0000000141D1EC18;   // 0x0000000141D1EC18
extern U64 g_0000000141D1EBF8;   // 0x0000000141D1EBF8
extern U64 g_0000000141D1EBE0;   // 0x0000000141D1EBE0
extern U64 g_0000000141D1EBF0;   // 0x0000000141D1EBF0
void sub_00000001415C63F0();   // 0x00000001415C63F0
extern "C" int atexit(void (*pFunction)());

// Dynamic initializer of a static int-keyed table built from five entries (keys 0, 1, 2, 3 and 5); registers its destructor.
// 0x000000014004AB20
void sub_000000014004AB20()
{
    InitPair_14004AB20 aPairs[5] = {
        { 0, g_0000000141D1EC18 },
        { 1, g_0000000141D1EC18 },
        { 2, g_0000000141D1EBF8 },
        { 3, g_0000000141D1EBE0 },
        { 5, g_0000000141D1EBF0 },
    };
    Range_140C35540 tRange;
    tRange.pBegin = reinterpret_cast<const Pair_140C35540*>(aPairs);
    tRange.pEnd = reinterpret_cast<const Pair_140C35540*>(aPairs + 5);
    sub_0000000140C35540(&g_0000000141E560D0, &tRange);
    atexit(sub_00000001415C63F0);
}

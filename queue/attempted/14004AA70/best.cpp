using U64=unsigned long long;
struct BlzIntHashNode;
struct BlzIntHashTable{U64 nBucketCount;BlzIntHashNode**ppBuckets;U64 nSize;float fMaxLoadFactor;};

struct Pair_140BBA530{int nKey;int nPad;U64 nValue;};
struct Range_140BBA530{const Pair_140BBA530*pBegin;const Pair_140BBA530*pEnd;};
BlzIntHashTable* sub_0000000140BBA530(BlzIntHashTable*self,const Range_140BBA530*range);   // 0x0000000140BBA530

struct InitPair_14004AA70
{
    int nKey;
    U64 nValue;
};

extern BlzIntHashTable g_0000000141D66D28;   // 0x0000000141D66D28
extern U64 g_0000000141D1EC18;   // 0x0000000141D1EC18
extern U64 g_0000000141C2FA28;   // 0x0000000141C2FA28
extern U64 g_0000000141C2FA10;   // 0x0000000141C2FA10
extern U64 g_0000000141C2FA20;   // 0x0000000141C2FA20
void sub_0000000141537C50();   // 0x0000000141537C50
extern "C" int atexit(void (*pFunction)());

// Dynamic initializer of a static int-keyed table built from five entries (keys 0, 1, 2, 3 and 5); registers its destructor.
// 0x000000014004AA70
void sub_000000014004AA70()
{
    InitPair_14004AA70 aPairs[5] = {
        { 0, g_0000000141D1EC18 },
        { 1, g_0000000141D1EC18 },
        { 2, g_0000000141C2FA28 },
        { 3, g_0000000141C2FA10 },
        { 5, g_0000000141C2FA20 },
    };
    Range_140BBA530 tRange;
    tRange.pBegin = reinterpret_cast<const Pair_140BBA530*>(aPairs);
    tRange.pEnd = reinterpret_cast<const Pair_140BBA530*>(aPairs + 5);
    sub_0000000140BBA530(&g_0000000141D66D28, &tRange);
    atexit(sub_0000000141537C50);
}

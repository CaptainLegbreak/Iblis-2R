#include <intrin.h>
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct PoolStrc
{
    virtual void v00();
    virtual void v08();
    virtual unsigned int GetNeeded();       // 0x10

    unsigned int nMultiplier;               // 0x08
    unsigned int nTotal;                    // 0x0C
    void* pEntries;                         // 0x10
    char pad18[0x48 - 0x18];
    char tLock[0x28];                       // 0x48  CRITICAL_SECTION
    unsigned int nStale;                    // 0x70
};
void sub_0000000140EE72F0(void* pThis);   // 0x0000000140EE72F0
// iblis: differs locks the pool; the matched source passes the caller's spare argument registers through
void sub_0000000140EE6060(PoolStrc* pThis);   // 0x0000000140EE6060

struct Mixer_140EC8520
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
    virtual PoolStrc* GetPool();            // 0x58

    char unk0x08[0xB8 - 8];
    int bConfigured;                        // 0xB8
    unsigned int nMinMultiplier;            // 0xBC
    unsigned int nMaxMultiplier;            // 0xC0
    int nC4;                                // 0xC4
    float fSinceChange;                     // 0xC8
    char unkCC[0x1C8 - 0xCC];
    PoolStrc tMainPool;                     // 0x1C8

    bool SetMultiplier(unsigned int nMultiplier);   // 0x0000000140EC8520
    void Update();
};
static inline unsigned int FloorLog2(unsigned int nValue)
{
    unsigned long nIndex;
    _BitScanReverse(&nIndex, nValue);
    return nIndex;
}
inline unsigned int Min(unsigned int a, unsigned int b) { return b >= a ? a : b; }
inline unsigned int Max(unsigned int a, unsigned int b) { return a > b ? a : b; }

// Adapts the mixer's buffer multiplier to what is waiting in the main pool, then tidies the output pool.
// 0x0000000140EC83F0
void Mixer_140EC8520::Update()
{
    const unsigned int nOld = tMainPool.nMultiplier;
    fSinceChange += 1.0f;
    const unsigned int nShift = FloorLog2(nOld);
    const unsigned int n = tMainPool.GetNeeded() >> nShift;
    // Far from one step's worth: worth a change, though not often; more than two steps' worth is changed at once.
    const bool bLarge = n >= 0x20;
    const bool bSmall = n <= 4;
    for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: an empty loop, no code; settles which of the two tests gets cl and which dl
    bool bChange = bSmall;
    bChange |= bLarge;
    bChange = fSinceChange > 50.0f ? bChange : false;
    bChange |= n >= 0x40;
    if (bChange)
    {
        const unsigned int nNew = n >= 0x20 ? Min(1u << (nShift + 1), nMaxMultiplier) : Max(1u << (nShift - 1), nMinMultiplier);
        if (nNew != nOld)
        {
            SetMultiplier(nNew);
            fSinceChange = 0.0f;
        }
    }
    if (GetPool()->nStale)
    {
        PoolStrc* const pPool = GetPool();
        sub_0000000140EE72F0(pPool);
        sub_0000000140EE6060(pPool);
        LeaveCriticalSection((_RTL_CRITICAL_SECTION*)pPool->tLock);
    }
}

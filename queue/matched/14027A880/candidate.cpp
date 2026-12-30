#include "D2Assert.h"

typedef long long __time64_t;
extern "C" __time64_t common_time(__time64_t* pTime);   // 0x00000001414E7F94

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_14027B5C0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10  negative: storage not owned

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = 0;
        }
    }
};
// A zone that can be made a terror zone.
struct Element_14027B5C0
{
    int nZoneId;                            // 0x00
    Buffer_14027B5C0 tBuffer;               // 0x08
    char unk0x20[0x368 - 0x20];
};
struct Span_14027B660
{
    const Element_14027B5C0* pData;           // 0x00
    unsigned long long nCount;              // 0x08

    const Element_14027B5C0* begin() const { return pData; }
    const Element_14027B5C0* end() const { return pData + nCount; }
};
struct ZoneGroup_14027A880
{
    int nId;                                // 0x00
    Span_14027B660 tZones;                  // 0x08
    char unk0x18[8];
};
struct Config_14027B070
{
    char unk0x000[0x18];
    int n18;                                // 0x018
    int n1C;                                // 0x01C
    char unk0x020[0x268 - 0x20];
    ZoneGroup_14027A880* pGroups;           // 0x268
    unsigned long long nGroups;             // 0x270
};
struct Array_14027B5C0
{
    Element_14027B5C0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_14027B5C0() {}
    Element_14027B5C0& operator[](unsigned long long nIndex) { return pData[nIndex]; }
    unsigned long long size() const { return nCount; }
};
struct Array_14027B660;
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) Array_14027B660* sub_000000014027B660(Array_14027B660* pThis, const Span_14027B660* pSpan);   // 0x000000014027B660
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) void sub_000000014027B5C0(Array_14027B5C0* pArray);   // 0x000000014027B5C0

struct Zones_14027A880 : Array_14027B5C0
{
    Zones_14027A880(const Span_14027B660& tZones) { sub_000000014027B660(reinterpret_cast<Array_14027B660*>(this), &tZones); }
    __forceinline ~Zones_14027A880()
    {
        Element_14027B5C0* pEnd = pData + nCount;
        for (Element_14027B5C0* p = pData; p != pEnd; ++p)
            p->tBuffer.Release();
        if (!bNotOwned)
        {
            Element_14027B5C0* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct alignas(16) TakenZones_14027A880 : Array_14027B5C0
{
    alignas(8) char aInline[40 * sizeof(Element_14027B5C0)];// 0x18

    TakenZones_14027A880()
    {
        pData = reinterpret_cast<Element_14027B5C0*>(aInline);
        nCount = 0;
        nCapacity = 40;
        bNotOwned = 1;
    }
    ~TakenZones_14027A880() { sub_000000014027B5C0(this); }
};
struct Arg3_14027A310;
struct Arg4_14027A310;
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) void sub_000000014027A310(Array_14027B5C0* pGroups, Array_14027B5C0* pTaken, Arg3_14027A310* pArg3, Arg4_14027A310* pArg4, int nArg5, int nArg6);   // 0x000000014027A310
Config_14027B070* sub_0000000140279E90(__time64_t nTime, int nFlags);   // 0x0000000140279E90
void sub_0000000140279340(void* pA, const char* szFormat, ...);   // 0x0000000140279340

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};
__forceinline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)nSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    return (unsigned int)nSeed;
}
__forceinline unsigned int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (nMax & (nMax - 1))
        return SEED_Roll(pSeed) % (unsigned int)nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}
template <class Iter, class Test>
inline Iter FindIf(Iter pFirst, Iter pLast, Test fnTest)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (fnTest(*pFirst))
            break;
    }
    return pFirst;
}

// Picks a zone of a group at random for a terror zone set by hand: one of those the arguments leave, or else one that they put last.
// 0x000000014027A880
const Element_14027B5C0* sub_000000014027A880(int nGroupId, D2SeedStrc* pSeed, Arg3_14027A310* pArg3, Arg4_14027A310* pArg4)
{
    const __time64_t nNow = common_time(nullptr);
    Config_14027B070* pConfig = sub_0000000140279E90(nNow, 0);
    if (!pConfig)
    {
        sub_0000000140279340((void*)"Desecrate", "DesecrateGetManualZoneForZoneGroup - No config found.");
        return nullptr;
    }
    ZoneGroup_14027A880* pGroup = FindIf(pConfig->pGroups, pConfig->pGroups + pConfig->nGroups, [nGroupId](const ZoneGroup_14027A880& tGroup) { return nGroupId == tGroup.nId; });
    if (pGroup == pConfig->pGroups + pConfig->nGroups)
    {
        sub_0000000140279340((void*)"Desecrate", "DesecrateGetManualZoneForZoneGroup - No zone group with id %d found.", nGroupId);
        return nullptr;
    }
    if (pGroup->tZones.nCount <= 0)
    {
        sub_0000000140279340((void*)"Desecrate", "DesecrateGetManualZoneForZoneGroup - Zone group with id %d has no zones.", nGroupId);
        return nullptr;
    }
    const Span_14027B660& tAll = pGroup->tZones;
    Zones_14027A880 tZones(tAll);
    TakenZones_14027A880 tTaken;
    sub_000000014027A310(&tZones, &tTaken, pArg3, pArg4, pConfig->n18, pConfig->n1C);
    if (tZones.size() > 0)
    {
        const unsigned int nPick = SEED_RollLimited(pSeed, (int)tZones.size());
        const Element_14027B5C0& tPick = tZones[nPick];
        return FindIf(tAll.begin(), tAll.end(), [&tPick](const Element_14027B5C0& tZone) { return tZone.nZoneId == tPick.nZoneId; });
    }
    if (tTaken.size() > 0)
    {
        const unsigned int nPick = SEED_RollLimited(pSeed, (int)tTaken.size());
        const Element_14027B5C0& tPick = tTaken[nPick];
        return FindIf(tAll.begin(), tAll.end(), [&tPick](const Element_14027B5C0& tZone) { return tZone.nZoneId == tPick.nZoneId; });
    }
    sub_0000000140279340((void*)"Desecrate", "DesecrateGetManualZoneForZoneGroup - No zones or deprioritized zones remaining for zone group %d.", nGroupId);
    return nullptr;
}

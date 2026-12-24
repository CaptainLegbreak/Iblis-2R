// iblis: std:c++17
// iblis: tls:exe
#include <algorithm>
#include <array>
#include <new>
#include <tuple>
#include <vector>

// The game's entity registry follows EnTT: a set of entities with a paged index, and beside it the components.
struct Set_140171770
{
    virtual ~Set_140171770();
    std::vector<unsigned int*> aPages;         // 0x08
    std::vector<unsigned int> aEntities;       // 0x20

    struct Iterator
    {
        const std::vector<unsigned int>* pEntities;
        long long nIndex;

        Iterator& operator++() { --nIndex; return *this; }
        const unsigned int& operator*() const { return (*pEntities)[(unsigned long long)(nIndex - 1)]; }
        bool operator!=(const Iterator& tOther) const { return nIndex != tOther.nIndex; }
    };
    Iterator begin() const { return Iterator{&aEntities, (long long)aEntities.size()}; }
    Iterator end() const { return Iterator{&aEntities, 0}; }

    static unsigned long long Page(unsigned int nEntity) { return (nEntity & 0xFFFFF) / 256; }
    static unsigned long long Offset(unsigned int nEntity) { return nEntity & 255; }
    static bool IsNull(unsigned int nEntity) { return (nEntity & 0xFFFFF) == 0xFFFFF; }
    bool Contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = Page(nEntity);
        return nPage < aPages.size() && aPages[nPage] && !IsNull(aPages[nPage][Offset(nEntity)]);
    }
    unsigned long long Size() const { return aEntities.size(); }
    unsigned long long Index(unsigned int nEntity) const { return aPages[Page(nEntity)][Offset(nEntity)]; }
};
struct Pool_140175400 : Set_140171770 {};      // 0xD0 bytes a component
struct Pool_140175610 : Set_140171770 {};
struct Pool_1401739D0 : Set_140171770 {};
struct Pool_140173C70 : Set_140171770 {};

struct Registry_140175400
{
    Pool_140175400& Assure();   // 0x0000000140175400
};
struct Registry_140175610
{
    Pool_140175610& Assure();   // 0x0000000140175610
};
struct Registry_1401739D0
{
    Pool_1401739D0& Assure();   // 0x00000001401739D0
};
struct Registry_140173C70
{
    Pool_140173C70& Assure();   // 0x0000000140173C70
};
// The entity registry; each component has its own Assure, which finds its pool or makes it.
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct D2UnitStrc;
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct D2CoordStrc
{
    int nX;                                    // 0x00
    int nY;                                    // 0x04

    D2CoordStrc() : nX(0), nY(0) {}
    
};
void sub_00000001402378D0(D2UnitStrc* pUnit, D2CoordStrc* pCoords);   // 0x00000001402378D0
long long common_time(long long* pTime);   // 0x00000001414E7F94

struct Optional_140171770
{
    alignas(8) char aValue[8];                 // 0x00, a D2CoordStrc when bSet
    bool bSet;                                 // 0x08

    D2CoordStrc& Value() { return *(D2CoordStrc*)aValue; }
    const D2CoordStrc& Value() const { return *(const D2CoordStrc*)aValue; }
    Optional_140171770() : bSet(false) {}
    Optional_140171770(const Optional_140171770& tOther) : bSet(tOther.bSet)
    {
        if (bSet)
            new (aValue) D2CoordStrc(tOther.Value());
    }
    Optional_140171770(Optional_140171770&& tOther) : bSet(tOther.bSet)
    {
        if (bSet)
            new (aValue) D2CoordStrc(std::move(tOther.Value()));
    }
    ~Optional_140171770() { bSet = false; }
    D2CoordStrc& Emplace()
    {
        new (aValue) D2CoordStrc();
        bSet = true;
        return Value();
    }
};

struct FuncFind_140171770 { Optional_140171770& tPlace; };
struct Func_140171770
{
    Optional_140171770 tPlace;                 // 0x00
    void* pRegistry;             // 0x10
};

template <class A, class B> struct View_140171770
{
    std::tuple<A*, B*> tPools;                       // 0x00, the last one first
    std::array<const Set_140171770*, 0> aExclude;    // 0x10
    const Set_140171770* pSmallest;                  // 0x18

    View_140171770(A& tA, B& tB) : tPools(&tA, &tB), pSmallest(Candidate()) {}
    const Set_140171770* Candidate() const
    {
        return (std::min)({static_cast<const Set_140171770*>(std::get<0>(tPools)), static_cast<const Set_140171770*>(std::get<1>(tPools))},
            [](const auto* pLeft, const auto* pRight) { return pLeft->Size() < pRight->Size(); });
    }
};
struct ViewB : View_140171770<Pool_140175400, Pool_140175610>
{
    using View_140171770::View_140171770;
    void Each(FuncFind_140171770 tFunc) const;   // 0x0000000140173420
};
struct ViewC : View_140171770<Pool_140175400, Pool_1401739D0>
{
    using View_140171770::View_140171770;
    void Each(Func_140171770 tFunc) const;   // 0x0000000140173600
};
struct ViewD : View_140171770<Pool_140175400, Pool_140173C70>
{
    using View_140171770::View_140171770;
    void Each(Func_140171770 tFunc) const;   // 0x00000001401737E0
};

// A Mersenne twister, seeded with the time.
struct Random_140171770
{
    unsigned int aState[624];                  // 0x000
    unsigned int nIndex;                       // 0x9C0

    explicit Random_140171770(unsigned int nSeed)
    {
        if (!nSeed)
            nSeed = 1;
        aState[0] = nSeed;
        for (unsigned long long i = 1; i < 624; ++i)
            aState[i] = 0x6C078965 * (aState[i - 1] ^ (aState[i - 1] >> 30)) + (unsigned int)i;
        nIndex = 624;
    }
};

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static (in the comment
// at its place) was tried and gives every instruction, but it cuts the constructor in two pieces at the end of the function,
// its loop first, where the original has it in one piece behind the guard. The footer stands in a namespace here, because
// under both plain names the compiler takes the block for one that hardly ever runs.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern Random_140171770 g_0000000141E9C290;   // 0x0000000141E9C290
extern int g_0000000141E9C284;   // 0x0000000141E9C284


// Finds the listening place, the player's or else the one of the last entity of a pair of
// pools, and runs the two checks on the entities near it.
// 0x0000000140171770
void sub_0000000140171770()
{
    Optional_140171770 tPlace;
    if (D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex))
    {
        sub_00000001402378D0(pPlayer, &tPlace.Emplace());
    }
    else
    {
        void* pRegistry = sub_000000014066B4D0();
        ViewB{((Registry_140175400*)pRegistry)->Assure(), ((Registry_140175610*)pRegistry)->Assure()}.Each(FuncFind_140171770{tPlace});
    }
    if (!tPlace.bSet)
        return;

    // static Random_140171770 s_tRandom((unsigned int)common_time(nullptr));
    if (g_0000000141E9C284 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141E9C284);
        if (g_0000000141E9C284 == -1)
        {
            new (&g_0000000141E9C290) Random_140171770((unsigned int)common_time(nullptr));
            crt::_Init_thread_footer(&g_0000000141E9C284);
        }
    }

    void* pRegistry = sub_000000014066B4D0();
    const Func_140171770 tFunc{tPlace, pRegistry};
    {
        ViewC tView{((Registry_140175400*)pRegistry)->Assure(), ((Registry_1401739D0*)pRegistry)->Assure()};
        tView.Each(tFunc);
    }
    {
        Pool_140175400& tA = ((Registry_140175400*)pRegistry)->Assure();
        Pool_140173C70& tD = ((Registry_140173C70*)pRegistry)->Assure();
        ViewD tView{tA, tD};
        tView.Each(tFunc);
    }
}

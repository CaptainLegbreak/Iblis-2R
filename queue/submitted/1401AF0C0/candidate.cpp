// iblis: std:c++17
// iblis: tls:exe
#include <algorithm>
#include <array>
#include <new>
#include <tuple>
#include <vector>

// The game's entity registry follows EnTT: a set of entities with a paged index, and beside it the components.
struct Set_1401AF0C0
{
    virtual ~Set_1401AF0C0();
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
struct Pool_1401B2D50 : Set_1401AF0C0 {};      // 0xD0 bytes a component
struct Pool_1401B2F60 : Set_1401AF0C0 {};
struct Pool_1401B1320 : Set_1401AF0C0 {};
struct Pool_1401B15C0 : Set_1401AF0C0 {};

struct Registry_1401B2D50
{
    Pool_1401B2D50& Assure();   // 0x00000001401B2D50
};
struct Registry_1401B2F60
{
    Pool_1401B2F60& Assure();   // 0x00000001401B2F60
};
struct Registry_1401B1320
{
    Pool_1401B1320& Assure();   // 0x00000001401B1320
};
struct Registry_1401B15C0
{
    Pool_1401B15C0& Assure();   // 0x00000001401B15C0
};
// The entity registry; each component has its own Assure, which finds its pool or makes it.
void* sub_00000001406DB100();   // 0x00000001406DB100

struct D2UnitStrc;
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct D2CoordStrc
{
    int nX;                                    // 0x00
    int nY;                                    // 0x04

    D2CoordStrc() : nX(0), nY(0) {}
    
};
void sub_000000014027E820(D2UnitStrc* pUnit, D2CoordStrc* pCoords);   // 0x000000014027E820
long long common_time(long long* pTime);   // 0x000000014157A840

struct Optional_1401AF0C0
{
    alignas(8) char aValue[8];                 // 0x00, a D2CoordStrc when bSet
    bool bSet;                                 // 0x08

    D2CoordStrc& Value() { return *(D2CoordStrc*)aValue; }
    const D2CoordStrc& Value() const { return *(const D2CoordStrc*)aValue; }
    Optional_1401AF0C0() : bSet(false) {}
    Optional_1401AF0C0(const Optional_1401AF0C0& tOther) : bSet(tOther.bSet)
    {
        if (bSet)
            new (aValue) D2CoordStrc(tOther.Value());
    }
    Optional_1401AF0C0(Optional_1401AF0C0&& tOther) : bSet(tOther.bSet)
    {
        if (bSet)
            new (aValue) D2CoordStrc(std::move(tOther.Value()));
    }
    ~Optional_1401AF0C0() { bSet = false; }
    D2CoordStrc& Emplace()
    {
        new (aValue) D2CoordStrc();
        bSet = true;
        return Value();
    }
};

struct FuncFind_1401AF0C0 { Optional_1401AF0C0& tPlace; };
struct Func_1401AF0C0
{
    Optional_1401AF0C0 tPlace;                 // 0x00
    void* pRegistry;             // 0x10
};

template <class A, class B> struct View_1401AF0C0
{
    std::tuple<A*, B*> tPools;                       // 0x00, the last one first
    std::array<const Set_1401AF0C0*, 0> aExclude;    // 0x10
    const Set_1401AF0C0* pSmallest;                  // 0x18

    View_1401AF0C0(A& tA, B& tB) : tPools(&tA, &tB), pSmallest(Candidate()) {}
    const Set_1401AF0C0* Candidate() const
    {
        return (std::min)({static_cast<const Set_1401AF0C0*>(std::get<0>(tPools)), static_cast<const Set_1401AF0C0*>(std::get<1>(tPools))},
            [](const auto* pLeft, const auto* pRight) { return pLeft->Size() < pRight->Size(); });
    }
};
struct ViewB : View_1401AF0C0<Pool_1401B2D50, Pool_1401B2F60>
{
    using View_1401AF0C0::View_1401AF0C0;
    void Each(FuncFind_1401AF0C0 tFunc) const;   // 0x00000001401B0D70
};
struct ViewC : View_1401AF0C0<Pool_1401B2D50, Pool_1401B1320>
{
    using View_1401AF0C0::View_1401AF0C0;
    void Each(Func_1401AF0C0 tFunc) const;   // 0x00000001401B0F50
};
struct ViewD : View_1401AF0C0<Pool_1401B2D50, Pool_1401B15C0>
{
    using View_1401AF0C0::View_1401AF0C0;
    void Each(Func_1401AF0C0 tFunc) const;   // 0x00000001401B1130
};

// A Mersenne twister, seeded with the time.
struct Random_1401AF0C0
{
    unsigned int aState[624];                  // 0x000
    unsigned int nIndex;                       // 0x9C0

    explicit Random_1401AF0C0(unsigned int nSeed)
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
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static (in the comment
// at its place) was tried and gives every instruction, but it cuts the constructor in two pieces at the end of the function,
// its loop first, where the original has it in one piece behind the guard. The footer stands in a namespace here, because
// under both plain names the compiler takes the block for one that hardly ever runs.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern Random_1401AF0C0 g_0000000141F8B6A0;   // 0x0000000141F8B6A0
extern int g_0000000141F8B694;   // 0x0000000141F8B694


// Finds the listening place, the player's or else the one of the last entity of a pair of
// pools, and runs the two checks on the entities near it.
// 0x00000001401AF0C0
void sub_00000001401AF0C0()
{
    Optional_1401AF0C0 tPlace;
    if (D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex))
    {
        sub_000000014027E820(pPlayer, &tPlace.Emplace());
    }
    else
    {
        void* pRegistry = sub_00000001406DB100();
        ViewB{((Registry_1401B2D50*)pRegistry)->Assure(), ((Registry_1401B2F60*)pRegistry)->Assure()}.Each(FuncFind_1401AF0C0{tPlace});
    }
    if (!tPlace.bSet)
        return;

    // static Random_1401AF0C0 s_tRandom((unsigned int)common_time(nullptr));
    if (g_0000000141F8B694 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F8B694);
        if (g_0000000141F8B694 == -1)
        {
            new (&g_0000000141F8B6A0) Random_1401AF0C0((unsigned int)common_time(nullptr));
            crt::_Init_thread_footer(&g_0000000141F8B694);
        }
    }

    void* pRegistry = sub_00000001406DB100();
    const Func_1401AF0C0 tFunc{tPlace, pRegistry};
    {
        ViewC tView{((Registry_1401B2D50*)pRegistry)->Assure(), ((Registry_1401B1320*)pRegistry)->Assure()};
        tView.Each(tFunc);
    }
    {
        Pool_1401B2D50& tA = ((Registry_1401B2D50*)pRegistry)->Assure();
        Pool_1401B15C0& tD = ((Registry_1401B15C0*)pRegistry)->Assure();
        ViewD tView{tA, tD};
        tView.Each(tFunc);
    }
}

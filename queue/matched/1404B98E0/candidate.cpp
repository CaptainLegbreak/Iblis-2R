// iblis: std:c++17
// One frame's update of the world: the timed systems first, then the lists that the components register in.
#include <algorithm>
#include <cstdint>
#include <tuple>
namespace entt { enum class entity : std::uint32_t; }
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* pCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

inline unsigned long long ToNs(unsigned long long n, unsigned long long f) { return n % f * 1000000000 / f + n / f * 1000000000; }
// The time in nanoseconds.
inline unsigned long long GetTime()
{
    long long nCount;
    QueryPerformanceCounter(&nCount);
    const unsigned long long nTime = nCount;
    const unsigned long long nFrequency = g_0000000141C2D860();
    return nTime % nFrequency * 1000000000 / nFrequency + nTime / nFrequency * 1000000000;
}

struct Stats_1404B98E0
{
    char aUnknown00[0x60];
    unsigned long long nTime;               // 0x60
    char aUnknown68[0x78];
};
extern Stats_1404B98E0 g_0000000141C1C518[];   // 0x0000000141C1C518
// iblis: differs the same 0xE0-byte entries; this unit writes the time at +0x60, the other one its counters at the start
extern unsigned int g_0000000141C1C7A0;   // 0x0000000141C1C7A0

extern float g_0000000141ACC14C;   // 0x0000000141ACC14C

struct Registry_1405A66C0;
Registry_1405A66C0* sub_00000001405A66C0();   // 0x00000001405A66C0
void sub_00000001405A7AF0(Registry_1405A66C0* pOwner, float fTime);   // 0x00000001405A7AF0
void sub_00000001405A8240(Registry_1405A66C0* pOwner, float fTime);   // 0x00000001405A8240
void sub_00000001405A88A0();   // 0x00000001405A88A0

struct System_1404D6780
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Update(float fTime);
};
struct Context_1404D6780
{
    System_1404D6780** pData;               // 0x00
    unsigned long long nCount;              // 0x08
    System_1404D6780** begin() { return pData; }
    System_1404D6780** end() { return pData + nCount; }
};
Context_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780
// iblis: differs the same record under this unit's own type name

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
void sub_000000014080D860(Instance_14152C930* pInstance);   // 0x000000014080D860
void sub_000000014080E540(Instance_14152C930* pInstance);   // 0x000000014080E540
void sub_000000014080E7F0(Instance_14152C930* pInstance);   // 0x000000014080E7F0
void sub_000000014080EE60(Instance_14152C930* pInstance);   // 0x000000014080EE60

void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct Packed_1404B98E0
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
};
// entt::basic_sparse_set, as far as it matters here.
struct SparseSet_1404B98E0
{
    void* pVtbl;                            // 0x00
    void* aSparse[3];                       // 0x08
    Packed_1404B98E0 packed;                // 0x20
    unsigned long long size() const { return packed.size(); }
};
struct Pool_140538480 : SparseSet_1404B98E0 {};
struct Pool_14053CC70 : SparseSet_1404B98E0 {};
struct Pool_1405255E0 : SparseSet_1404B98E0 {};
struct Pool_14053CE60 : SparseSet_1404B98E0 {};
struct Pool_14053CA80 : SparseSet_1404B98E0 {};
struct Pool_140525150 : SparseSet_1404B98E0 {};
// One registry: each pool getter keeps the class it was verified under.
struct Registry_140538480
{
    Pool_140538480& Assure();   // 0x0000000140538480
};
struct Registry_14053CC70
{
    Pool_14053CC70& Assure();   // 0x000000014053CC70
};
struct Registry_1405255E0
{
    Pool_1405255E0& Assure();   // 0x00000001405255E0
};
struct Registry_14053CE60
{
    Pool_14053CE60& Assure();   // 0x000000014053CE60
};
struct Registry_140525150
{
    Pool_140525150& Assure();   // 0x0000000140525150
};
struct Registry_14053CA80
{
    Pool_14053CA80& Assure();   // 0x000000014053CA80
};

// The view over the components of First and Second without those of the other two; Get names the registry that finds each pool.
template <class RegistryA, class RegistryB, class RegistryC, class RegistryD>
struct View_1404B98E0
{
    template <class Registry> static auto& Get(void* pRegistry) { return static_cast<Registry*>(pRegistry)->Assure(); }
    template <class Registry> using Pool = std::remove_reference_t<decltype(static_cast<Registry*>(nullptr)->Assure())>;

    std::tuple<Pool<RegistryA>*, Pool<RegistryB>*> pools;                // 0x00
    std::tuple<const Pool<RegistryC>*, const Pool<RegistryD>*> filter;   // 0x10
    const SparseSet_1404B98E0* view;                                     // 0x20

    // Non-original: the int that nobody reads settles which of the two sizes the search for the smallest pool loads first.
    View_1404B98E0(Pool<RegistryA>& tFirst, Pool<RegistryB>& tSecond, void* pRegistry, int)
        : pools{ &tFirst, &tSecond }, filter{ &Get<RegistryC>(pRegistry), &Get<RegistryD>(pRegistry) }, view{ Smallest(&tFirst, &tSecond) }
    {
    }
    
    static const SparseSet_1404B98E0* Smallest(const SparseSet_1404B98E0* a, const SparseSet_1404B98E0* b)
    {
        return (std::min)({ a, b }, [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }
};

struct Component_1404B98E0;
struct VisitE_1404B98E0
{
    Registry_1405A66C0* pOwner;             // 0x00
    float fTime;                            // 0x08
    void operator()(const entt::entity, Component_1404B98E0&) const;
};
struct VisitA_1404B98E0
{
    Registry_1405A66C0* pOwner;             // 0x00
    float fTime;                            // 0x08
    void operator()(const entt::entity, Component_1404B98E0&) const;
};
// Non-original noalias on the two visits: the link saw that neither keeps the view it gets, so the pools stay in registers.
__declspec(noalias) void sub_00000001405ACB90(void* pView, VisitE_1404B98E0 tVisit);   // 0x00000001405ACB90
__declspec(noalias) void sub_00000001405ACE60(void* pView, VisitA_1404B98E0 tVisit);   // 0x00000001405ACE60

inline void Update(Registry_1405A66C0* pOwner, float fTime)
{
    void* pRegistry = sub_000000014066B4D0();
    View_1404B98E0<Registry_140538480, Registry_14053CC70, Registry_1405255E0, Registry_14053CE60> tViewA{ ((Registry_140538480*)pRegistry)->Assure(), ((Registry_14053CC70*)pRegistry)->Assure(), pRegistry, 0 };
    View_1404B98E0<Registry_140525150, Registry_14053CC70, Registry_1405255E0, Registry_14053CA80> tViewE{ ((Registry_140525150*)pRegistry)->Assure(), ((Registry_14053CC70*)pRegistry)->Assure(), pRegistry, 0 };
    sub_00000001405ACB90(&tViewE, VisitE_1404B98E0{ pOwner, fTime });
    sub_00000001405ACE60(&tViewA, VisitA_1404B98E0{ pOwner, fTime });
}

struct Timer_1404B98E0
{
    unsigned long long nStart;
    Timer_1404B98E0() : nStart(GetTime()) {}
    unsigned long long Stop() const { return GetTime() - nStart; }
};
inline void UpdateSystems(Context_1404D6780* pContext, float fTime)
{
    Timer_1404B98E0 tTimer;
    for (System_1404D6780* pSystem : *pContext)
        pSystem->Update(fTime);
    g_0000000141C1C518[g_0000000141C1C7A0].nTime = tTimer.Stop();
}

// 0x00000001404B98E0
void sub_00000001404B98E0()
{
    Registry_1405A66C0* pFirst = sub_00000001405A66C0();
    sub_00000001405A7AF0(pFirst, g_0000000141ACC14C);
    Context_1404D6780* pContext = sub_00000001404D6780();
    UpdateSystems(pContext, g_0000000141ACC14C);
    sub_000000014080D860(sub_00000001407EA880());
    sub_00000001405A66C0();
    sub_00000001405A88A0();
    sub_000000014080E540(sub_00000001407EA880());
    sub_000000014080E7F0(sub_00000001407EA880());
    Registry_1405A66C0* pOwner = sub_00000001405A66C0();
    Update(pOwner, g_0000000141ACC14C);
    Registry_1405A66C0* pLast = sub_00000001405A66C0();
    sub_00000001405A8240(pLast, g_0000000141ACC14C);
    sub_00000001405A66C0();
    sub_00000001405A88A0();
    sub_000000014080EE60(sub_00000001407EA880());
}

// iblis: std:c++17
#include <algorithm>
#include <tuple>

struct Packed_14052A9E0
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
};
// entt::basic_sparse_set
struct SparseSet_14052A9E0
{
    void* pVtbl;                    // 0x00
    void* aSparse[3];               // 0x08
    Packed_14052A9E0 packed;        // 0x20

    unsigned long long size() const { return packed.size(); }
};
struct Pool_14053A700 : SparseSet_14052A9E0 {};
struct Pool_14053A910 : SparseSet_14052A9E0 {};

struct Registry_14053A700
{
    Pool_14053A700& Assure();   // 0x000000014053A700
};
struct Registry_14053A910
{
    Pool_14053A910& Assure();   // 0x000000014053A910
};

void* sub_00000001406DB100();   // 0x00000001406DB100

// entt::basic_view over the two components: the smallest pool drives the iteration.
struct View_14052A9E0
{
    const std::tuple<const Pool_14053A700*, const Pool_14053A910*> pools;   // 0x00
    const std::tuple<> filter;                                             // 0x10
    const SparseSet_14052A9E0* const view;                                 // 0x18

    const SparseSet_14052A9E0* candidate() const
    {
        return (std::min)({ static_cast<const SparseSet_14052A9E0*>(std::get<const Pool_14053A700*>(pools)),
                            static_cast<const SparseSet_14052A9E0*>(std::get<const Pool_14053A910*>(pools)) },
                          [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }

    View_14052A9E0(const Pool_14053A700& a, const Pool_14053A910& b) noexcept
        : pools{ &a, &b }, filter{}, view{ candidate() }
    {
    }
};

// The functor each() calls: the translation's argument and the registry.
struct Visit_14052A9E0
{
    void* pArgument;                        // 0x00
    void** ppRegistry;                      // 0x08
};

void sub_00000001405359E0(View_14052A9E0* pView, Visit_14052A9E0 tVisit);   // 0x00000001405359E0

// Runs the level translation's visit over every entity that has both components.
// 0x000000014052A9E0
void sub_000000014052A9E0(void* pUnused, void* pArgument)
{
    void* pRegistry = sub_00000001406DB100();
    void* pCurrent = pRegistry;   // the visit captures pRegistry by reference; the pools are looked up through a copy
    Pool_14053A700& tFirst = ((Registry_14053A700*)pCurrent)->Assure();
    Pool_14053A910& tSecond = ((Registry_14053A910*)pCurrent)->Assure();
    View_14052A9E0 tView{ tFirst, tSecond };
    sub_00000001405359E0(&tView, Visit_14052A9E0{ pArgument, &pRegistry });
}

// iblis: std:c++17
#include <algorithm>
#include <tuple>

struct Packed_1404BC100
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
};
// entt::basic_sparse_set
struct SparseSet_1404BC100
{
    void* pVtbl;                    // 0x00
    void* aSparse[3];               // 0x08
    Packed_1404BC100 packed;        // 0x20

    unsigned long long size() const { return packed.size(); }
};
struct Pool_1404CBE60 : SparseSet_1404BC100 {};
struct Pool_1404CC070 : SparseSet_1404BC100 {};

struct Registry_1404CBE60
{
    Pool_1404CBE60& Assure();   // 0x00000001404CBE60
};
struct Registry_1404CC070
{
    Pool_1404CC070& Assure();   // 0x00000001404CC070
};

void* sub_000000014066B4D0();   // 0x000000014066B4D0

// entt::basic_view over the two components: the smallest pool drives the iteration.
struct View_1404BC100
{
    const std::tuple<const Pool_1404CBE60*, const Pool_1404CC070*> pools;   // 0x00
    const std::tuple<> filter;                                             // 0x10
    const SparseSet_1404BC100* const view;                                 // 0x18

    const SparseSet_1404BC100* candidate() const
    {
        return (std::min)({ static_cast<const SparseSet_1404BC100*>(std::get<const Pool_1404CBE60*>(pools)),
                            static_cast<const SparseSet_1404BC100*>(std::get<const Pool_1404CC070*>(pools)) },
                          [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }

    View_1404BC100(const Pool_1404CBE60& a, const Pool_1404CC070& b) noexcept
        : pools{ &a, &b }, filter{}, view{ candidate() }
    {
    }
};

// The functor each() calls: the translation's argument and the registry.
struct Visit_1404BC100
{
    void* pArgument;                        // 0x00
    void** ppRegistry;                      // 0x08
};

void sub_00000001404C7140(View_1404BC100* pView, Visit_1404BC100 tVisit);   // 0x00000001404C7140

// Runs the level translation's visit over every entity that has both components.
// 0x00000001404BC100
void sub_00000001404BC100(void* pUnused, void* pArgument)
{
    void* pRegistry = sub_000000014066B4D0();
    void* pCurrent = pRegistry;   // the visit captures pRegistry by reference; the pools are looked up through a copy
    Pool_1404CBE60& tFirst = ((Registry_1404CBE60*)pCurrent)->Assure();
    Pool_1404CC070& tSecond = ((Registry_1404CC070*)pCurrent)->Assure();
    View_1404BC100 tView{ tFirst, tSecond };
    sub_00000001404C7140(&tView, Visit_1404BC100{ pArgument, &pRegistry });
}

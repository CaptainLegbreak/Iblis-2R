// iblis: std:c++17
// EnTT: the view of two components and its each(), which walks the pool that has the fewest entities. The visit is a
// lambda that holds two members of the owner and a vector of the event.
#include <algorithm>
#include <memory>
#include <tuple>
#include <vector>

int sub_00000001401768B0();   // 0x00000001401768B0
int sub_00000001404D0AE0();   // 0x00000001404D0AE0

struct Packed_1404CC430
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
};
// entt::basic_sparse_set
struct SparseSet_1404CC430
{
    void* pVtbl;                    // 0x00
    void* aSparse[3];               // 0x08
    Packed_1404CC430 packed;        // 0x20

    unsigned long long size() const { return packed.size(); }
};
struct PoolA_1404CC430 : SparseSet_1404CC430
{
    static unsigned int TypeIndex() { return sub_00000001401768B0(); }
};
struct PoolB_1404CC430 : SparseSet_1404CC430
{
    static unsigned int TypeIndex() { return sub_00000001404D0AE0(); }
};

struct alignas(16) Vec_1404CC430
{
    float x, y, z, w;
};
struct Refs_1404CC430
{
    void* p00;
    void* p08;
};
struct Visit_1404CC430
{
    Refs_1404CC430 refs;            // 0x00
    Vec_1404CC430 vec;              // 0x10
};

struct View_1404CC430;
// The noalias marks are not original: link-time code generation knew that neither visit keeps or changes what it is handed.
__declspec(noalias) void sub_00000001404D0070(const View_1404CC430* pView, Visit_1404CC430 visit);   // 0x00000001404D0070
__declspec(noalias) void sub_00000001404D0200(const View_1404CC430* pView, Visit_1404CC430 visit);   // 0x00000001404D0200

struct View_1404CC430
{
    const std::tuple<const PoolA_1404CC430*, const PoolB_1404CC430*> pools;   // 0x00
    const std::tuple<> filter;                                    // 0x10
    const SparseSet_1404CC430* const view;                              // 0x18

    const SparseSet_1404CC430* candidate() const
    {
        return (std::min)({ static_cast<const SparseSet_1404CC430*>(std::get<const PoolA_1404CC430*>(pools)),
                            static_cast<const SparseSet_1404CC430*>(std::get<const PoolB_1404CC430*>(pools)) },
                          [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }

    void each(Visit_1404CC430 func) const
    {
        const auto [pPoolA, pPoolB] = pools;
        const SparseSet_1404CC430* const pDriver = view;
        if (pPoolA == pDriver)
            sub_00000001404D0070(this, func);
        if (pPoolB == pDriver)
            sub_00000001404D0200(this, func);
    }

    View_1404CC430() noexcept : view{} {}
    View_1404CC430(const PoolA_1404CC430& a, const PoolB_1404CC430& b) noexcept : pools{ &a, &b }, filter{}, view{ candidate() } {}
};

struct PoolData_1404CC430
{
    void* aPoly[4];                 // 0x00
    SparseSet_1404CC430* pPool;     // 0x20
};

struct Registry_1404CC430
{
    PoolData_1404CC430* pBegin;     // 0x00
    PoolData_1404CC430* pEnd;       // 0x08
    PoolData_1404CC430* pCapacity;  // 0x10

    unsigned long long size() const { return pEnd - pBegin; }

    template <typename Pool>
    const Pool* assure() const
    {
        const auto index = Pool::TypeIndex();
        return (!(index < size()) || !pBegin[index].pPool) ? nullptr : static_cast<const Pool*>(pBegin[index].pPool);
    }

    View_1404CC430 View() const
    {
        return [](auto*... cpools) { return (cpools && ...) ? View_1404CC430{ *cpools... } : View_1404CC430{}; }(
            assure<PoolA_1404CC430>(), assure<PoolB_1404CC430>());
    }
};

struct Owner_1404CC430
{
    Registry_1404CC430** ppRegistry;    // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
};

struct Event_1404CC430
{
    char pad00[0x70];
    Vec_1404CC430 vec;                  // 0x70
};

// Visits every entity that has both components, with the event's vector. The second argument is read by nothing.
// 0x00000001404CC430
void sub_00000001404CC430(Owner_1404CC430* pThis, void* pUnused, const Event_1404CC430* pEvent)
{
    const Vec_1404CC430 vec = pEvent->vec;
    const View_1404CC430 view = (*pThis->ppRegistry)->View();
    view.each(Visit_1404CC430{ { pThis->p08, pThis->p10 }, vec });
}

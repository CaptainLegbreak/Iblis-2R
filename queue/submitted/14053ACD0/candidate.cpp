// iblis: std:c++17
// EnTT: the view of two components and its each(), which walks the pool that has the fewest entities. The visit is a
// lambda that holds two members of the owner and a vector of the event.
#include <algorithm>
#include <memory>
#include <tuple>
#include <vector>

int sub_00000001401B4200();   // 0x00000001401B4200
int sub_000000014053F380();   // 0x000000014053F380

struct Packed_14053ACD0
{
    int* pBegin;
    int* pEnd;
    int* pCapacity;
    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
};
// entt::basic_sparse_set
struct SparseSet_14053ACD0
{
    void* pVtbl;                    // 0x00
    void* aSparse[3];               // 0x08
    Packed_14053ACD0 packed;        // 0x20

    unsigned long long size() const { return packed.size(); }
};
struct PoolA_14053ACD0 : SparseSet_14053ACD0
{
    static unsigned int TypeIndex() { return sub_00000001401B4200(); }
};
struct PoolB_14053ACD0 : SparseSet_14053ACD0
{
    static unsigned int TypeIndex() { return sub_000000014053F380(); }
};

struct alignas(16) Vec_14053ACD0
{
    float x, y, z, w;
};
struct Refs_14053ACD0
{
    void* p00;
    void* p08;
};
struct Visit_14053ACD0
{
    Refs_14053ACD0 refs;            // 0x00
    Vec_14053ACD0 vec;              // 0x10
};

struct View_14053ACD0;
// The noalias marks are not original: link-time code generation knew that neither visit keeps or changes what it is handed.
__declspec(noalias) void sub_000000014053E910(const View_14053ACD0* pView, Visit_14053ACD0 visit);   // 0x000000014053E910
__declspec(noalias) void sub_000000014053EAA0(const View_14053ACD0* pView, Visit_14053ACD0 visit);   // 0x000000014053EAA0

struct View_14053ACD0
{
    const std::tuple<const PoolA_14053ACD0*, const PoolB_14053ACD0*> pools;   // 0x00
    const std::tuple<> filter;                                    // 0x10
    const SparseSet_14053ACD0* const view;                              // 0x18

    const SparseSet_14053ACD0* candidate() const
    {
        return (std::min)({ static_cast<const SparseSet_14053ACD0*>(std::get<const PoolA_14053ACD0*>(pools)),
                            static_cast<const SparseSet_14053ACD0*>(std::get<const PoolB_14053ACD0*>(pools)) },
                          [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }

    void each(Visit_14053ACD0 func) const
    {
        const auto [pPoolA, pPoolB] = pools;
        const SparseSet_14053ACD0* const pDriver = view;
        if (pPoolA == pDriver)
            sub_000000014053E910(this, func);
        if (pPoolB == pDriver)
            sub_000000014053EAA0(this, func);
    }

    View_14053ACD0() noexcept : view{} {}
    View_14053ACD0(const PoolA_14053ACD0& a, const PoolB_14053ACD0& b) noexcept : pools{ &a, &b }, filter{}, view{ candidate() } {}
};

struct PoolData_14053ACD0
{
    void* aPoly[4];                 // 0x00
    SparseSet_14053ACD0* pPool;     // 0x20
};

struct Registry_14053ACD0
{
    PoolData_14053ACD0* pBegin;     // 0x00
    PoolData_14053ACD0* pEnd;       // 0x08
    PoolData_14053ACD0* pCapacity;  // 0x10

    unsigned long long size() const { return pEnd - pBegin; }

    template <typename Pool>
    const Pool* assure() const
    {
        const auto index = Pool::TypeIndex();
        return (!(index < size()) || !pBegin[index].pPool) ? nullptr : static_cast<const Pool*>(pBegin[index].pPool);
    }

    View_14053ACD0 View() const
    {
        return [](auto*... cpools) { return (cpools && ...) ? View_14053ACD0{ *cpools... } : View_14053ACD0{}; }(
            assure<PoolA_14053ACD0>(), assure<PoolB_14053ACD0>());
    }
};

struct Owner_14053ACD0
{
    Registry_14053ACD0** ppRegistry;    // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
};

struct Event_14053ACD0
{
    char pad00[0x70];
    Vec_14053ACD0 vec;                  // 0x70
};

// Visits every entity that has both components, with the event's vector. The second argument is read by nothing.
// 0x000000014053ACD0
void sub_000000014053ACD0(Owner_14053ACD0* pThis, void* pUnused, const Event_14053ACD0* pEvent)
{
    const Vec_14053ACD0 vec = pEvent->vec;
    const View_14053ACD0 view = (*pThis->ppRegistry)->View();
    view.each(Visit_14053ACD0{ { pThis->p08, pThis->p10 }, vec });
}

// 0x00000001407A2CA0  D2Prism: is a unit's translated entity missing a component?
// Looks the unit up in the unit translation (0x14076B220, a shared_ptr result), then asks the EnTT 3.6 registry
// (package_cache\entt\3.6.0.2, MIT, github.com/skypjack/entt) all_of<Component>(entity): valid() assert
// (registry.hpp 812), pool_if_exists (type_seq<Component>, a thread-safe function-local static), sparse-set contains.
// Returns true when there is no translation or the entity lacks the component. The component type is not known.
#include "D2Assert.h"

extern "C" unsigned long _tls_index;   // 0x00000001435B44C8

namespace entt {

using id_type = unsigned int;
enum class entity : unsigned int {};

namespace internal {

struct type_seq final
{
    static id_type next() noexcept
    {
        static id_type value{};
        return value++;
    }
};

}

template<typename Type, typename = void>
struct type_seq final
{
    static id_type value() noexcept
    {
        static const id_type value = internal::type_seq::next();
        return value;
    }
};

template<typename T>
class vector
{
public:
    unsigned long long size() const noexcept { return static_cast<unsigned long long>(_Mylast - _Myfirst); }
    const T& operator[](const unsigned long long _Pos) const noexcept { return _Myfirst[_Pos]; }

private:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};

class basic_sparse_set
{
public:
    static constexpr unsigned int entity_mask = 0xFFFFF;
    static constexpr unsigned long long page_size = 256;

    virtual ~basic_sparse_set();

    bool contains(const entity entt) const
    {
        const unsigned long long curr = page(entt);
        return (curr < sparse_size() && sparse_begin[curr] && (static_cast<unsigned int>(sparse_begin[curr][offset(entt)]) & entity_mask) != entity_mask);
    }

private:
    static unsigned long long page(const entity entt) { return (static_cast<unsigned int>(entt) & entity_mask) / page_size; }
    static unsigned long long offset(const entity entt) { return static_cast<unsigned int>(entt) & (page_size - 1); }
    unsigned long long sparse_size() const { return sparse_end - sparse_begin; }

    entity** sparse_begin;
    entity** sparse_end;
    entity** sparse_cap;
};

struct pool_data
{
    unsigned long long aInfo[4];
    basic_sparse_set* pool;
};

class registry
{
public:
    __forceinline bool valid(const entity e) const
    {
        const unsigned long long pos = static_cast<unsigned int>(e) & basic_sparse_set::entity_mask;
        return (pos < entities.size() && entities[pos] == e);
    }

    template<typename Component>
    const basic_sparse_set* pool_if_exists() const
    {
        const auto index = type_seq<Component>::value();
        return (!(index < static_cast<unsigned long long>(pools_end - pools_begin)) || !pools_begin[index].pool) ? nullptr : pools_begin[index].pool;
    }

    template<typename Component>
    bool all_of(const entity e) const
    {
#line 812 "package_cache\\entt\\3.6.0.2\\src\\entt\\entity\\registry.hpp"
        D2_ASSERT(valid(e));
        const basic_sparse_set* cpool = pool_if_exists<Component>();
        return cpool && cpool->contains(e);
    }

private:
    pool_data* pools_begin;
    pool_data* pools_end;
    pool_data* pools_cap;
    void* aUnknown18[3];
    vector<entity> entities;
};

}

extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nValue);

struct D2RefCountStrc
{
    virtual void Unknown0();
    virtual void Unknown8();
    virtual void Destroy();
    virtual void DeleteThis();

    void Decref()
    {
        if (_InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&nUses), -1) == 1)
        {
            Destroy();
            Decwref();
        }
    }

    void Decwref()
    {
        const long nOld = _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&nWeaks), -1);
        if (nOld - 1 == 0)
            DeleteThis();
    }

    unsigned long nUses;
    unsigned long nWeaks;
};

template<typename T>
struct D2SharedPtr
{
    T* pObject;
    D2RefCountStrc* pRefCount;

    ~D2SharedPtr()
    {
        if (pRefCount)
            pRefCount->Decref();
    }

    explicit operator bool() const { return pObject != nullptr; }
    T* operator->() const { return pObject; }
};

struct D2UnitStrc;

struct D2UnitTranslationStrc
{
    char aUnknown[0xA8];
    entt::entity nEntity;   // +0xA8
};

struct D2UnitTranslatorStrc
{
    D2SharedPtr<D2UnitTranslationStrc> Find(D2UnitStrc* pUnit, bool bArg3, bool bArg4);   // 0x000000014076B220
};

struct D2PrismContextStrc
{
    char aUnknown[0x20];
    D2UnitTranslatorStrc* pTranslator;   // +0x20
};

struct D2PrismComponent_142A97934;

template<typename T>
struct D2UniquePtr
{
    T* pObject;

    T* operator->() const { return pObject; }
};

D2PrismContextStrc* sub_0000000140685750();   // 0x0000000140685750
void* sub_00000001409124E0();   // 0x00000001409124E0
D2UniquePtr<entt::registry>& sub_00000001409124D0(void* pObject);   // 0x00000001409124D0

// 0x00000001407A2CA0
bool sub_00000001407A2CA0(void* pThis, D2UnitStrc* pUnit)
{
    D2SharedPtr<D2UnitTranslationStrc> spTranslation = sub_0000000140685750()->pTranslator->Find(pUnit, true, false);
    if (!spTranslation)
        return true;
    const D2UniquePtr<entt::registry>& pRegistry = sub_00000001409124D0(sub_00000001409124E0());
    return !pRegistry->all_of<D2PrismComponent_142A97934>(spTranslation->nEntity);
}

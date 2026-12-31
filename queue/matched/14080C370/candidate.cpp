// EnTT 3.6 (MIT): sigh_storage_mixin<T>::emplace: adds a component for an entity and tells the construction listeners.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <cstring>
#include <intrin.h>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The game's allocator object: Allocate is its second function, Free its fifth.
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A text with room for nRoom characters inside it.
template <int nRoom> struct Text_14080C370
{
    char* pData;                  // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[nRoom];                    // 0x18

    Text_14080C370(Text_14080C370&& t);
    Text_14080C370() { nSize = 0; pData = aBuffer; nCapacity = nRoom - 1; bLocal = 1; aBuffer[0] = 0;  }
    ~Text_14080C370()
    {
        if (!bLocal)
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct ControlBlock_14080C370
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void Delete();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    void ReleaseWeak()
    {
        const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nLeft - 1 == 0)
            Delete();
    }
};
struct Weak_14080C370
{
    void* pObject= nullptr;
    ControlBlock_14080C370* pControl= nullptr;
    Weak_14080C370(Weak_14080C370&& t);
    Weak_14080C370() {} 
    ~Weak_14080C370() { if (pControl) pControl->ReleaseWeak(); }
};
struct OptionalBool_14080C370
{
    bool bValue;                            // 0x00
    bool bHas;                              // 0x01

    OptionalBool_14080C370() : bHas(false) {} 
    OptionalBool_14080C370(OptionalBool_14080C370&& t);
    ~OptionalBool_14080C370() { bHas = false; }
};
struct Obj_14050DFB0
{
    Obj_14050DFB0(Obj_14050DFB0&& other) noexcept;   // 0x000000014050DFB0
};
struct Object_14050E0D0;
Object_14050E0D0* sub_000000014050E0D0(Object_14050E0D0* pThis, Object_14050E0D0* pFrom);   // 0x000000014050E0D0
struct Component_14080C370
{
    int n00 = -1;                           // 0x00
    Text_14080C370<0x40> tFirst;                  // 0x08
    int n60 = -1;                           // 0x60
    Text_14080C370<0x40> tSecond;                 // 0x68
    bool bC0 = true;                        // 0xC0
    OptionalBool_14080C370 tChoice;               // 0xC1
    Weak_14080C370 tOwner;                        // 0xC8

    Component_14080C370() = default;
    Component_14080C370(Component_14080C370&& t) = default;
    Component_14080C370& operator=(Component_14080C370&& t)
    {
        sub_000000014050E0D0(reinterpret_cast<Object_14050E0D0*>(this), reinterpret_cast<Object_14050E0D0*>(&t));
        return *this;
    }
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14080C370>
{
public:
    typedef Component_14080C370 value_type;
    allocator() {}
    Component_14080C370* allocate(size_t n) { return static_cast<Component_14080C370*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14080C370), alignof(Component_14080C370))); }
    void deallocate(Component_14080C370* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Component_14080C370>>::construct<Component_14080C370, Component_14080C370>(std::allocator<Component_14080C370>&, Component_14080C370* const pWhere, Component_14080C370&& tValue)
{
    new ((void*)pWhere) Obj_14050DFB0(reinterpret_cast<Obj_14050DFB0&&>(tValue));
}
template<> template<> Component_14080C370* std::vector<Component_14080C370>::_Emplace_reallocate<Component_14080C370>(Component_14080C370* const pWhere, Component_14080C370&& tValue);   // 0x000000014084DE90
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

typedef entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, Component_14080C370>>> Storage_14080C370;
template<> template<> entt::storage_traits<entt::entity, Component_14080C370>::storage_type* entt::registry::assure<Component_14080C370>();   // 0x0000000140526CE0
// iblis: differs EnTT's own name for it

template decltype(auto)
// 0x000000014080C370
entt::registry::emplace_or_replace<Component_14080C370>(const entt::entity nEntity);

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

struct Inner_1404B0A80
{
    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
};
// A text with room for nRoom characters inside it.
template <int nRoom> struct Text_14080C890
{
    char* pData;                  // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[nRoom];                    // 0x18

    Text_14080C890(Text_14080C890&& t) { new ((void*)this) Inner_1404B0A80(reinterpret_cast<Inner_1404B0A80&&>(t)); }
    Text_14080C890& operator=(Text_14080C890&& t);
    Text_14080C890() { pData = aBuffer; nSize = 0; nCapacity = nRoom - 1; bLocal = 1; aBuffer[0] = 0;  }
    ~Text_14080C890()
    {
        if (!bLocal)
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct ControlBlock_14080C890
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
struct Weak_14080C890
{
    void* pObject= nullptr;
    ControlBlock_14080C890* pControl= nullptr;
    Weak_14080C890() {} 
    Weak_14080C890& operator=(Weak_14080C890&& t);
    Weak_14080C890(Weak_14080C890&& t) : pObject(t.pObject), pControl(t.pControl) { t.pControl = nullptr; }
    ~Weak_14080C890() { if (pControl) pControl->ReleaseWeak(); }
};
struct Component_14080C890
{
    int n00 = -1;                        // 0x00
    Text_14080C890<0x40> tName;                   // 0x08
    Weak_14080C890 tRef;                          // 0x60

};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14080C890>
{
public:
    typedef Component_14080C890 value_type;
    allocator() {}
    Component_14080C890* allocate(size_t n) { return static_cast<Component_14080C890*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14080C890), alignof(Component_14080C890))); }
    void deallocate(Component_14080C890* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_14080C890* std::vector<Component_14080C890>::_Emplace_reallocate<Component_14080C890>(Component_14080C890* const pWhere, Component_14080C890&& tValue);   // 0x000000014084DC90
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

typedef entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, Component_14080C890>>> Storage_14080C890;
template<> template<> entt::storage_traits<entt::entity, Component_14080C890>::storage_type* entt::registry::assure<Component_14080C890>();   // 0x0000000140538CF0
// iblis: differs EnTT's own name for it

struct Component_14080CA80;
struct Registry_14080CA80;
struct Storage_14080CA80
{
    Component_14080CA80& Reset(Registry_14080CA80* pRegistry, unsigned int nEntity);   // 0x000000014080CA80
};

// EnTT's own body, with the pool's patch as the function it became.
template<> template<> decltype(auto)
// 0x000000014080C890
entt::registry::emplace_or_replace<Component_14080C890>(const entt::entity nEntity)
{
    auto* pPool = assure<Component_14080C890>();
    return pPool->contains(nEntity)
        ? reinterpret_cast<Component_14080C890&>(reinterpret_cast<Storage_14080CA80*>(pPool)->Reset(reinterpret_cast<Registry_14080CA80*>(this), static_cast<unsigned int>(nEntity)))
        : pPool->emplace(*this, nEntity);
}

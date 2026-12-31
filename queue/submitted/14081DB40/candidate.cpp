// EnTT 3.6 (MIT): sigh_storage_mixin<T>::emplace: adds a component for an entity and tells the construction listeners.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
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
template <int nRoom> struct Text_14081DB40
{
    char* pData = aBuffer;                  // 0x00
    unsigned long long nSize = 0;           // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[nRoom];                    // 0x18

    Text_14081DB40() { nCapacity = nRoom - 1; bLocal = 1; aBuffer[0] = 0; }
    ~Text_14081DB40()
    {
        if (!bLocal)
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Vector3_14081DB40 { float x, y, z; };
struct ControlBlock_14081DB40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void Delete();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                Delete();
        }
    }
};
struct SharedPtr_14081DB40
{
    void* pObject = nullptr;
    ControlBlock_14081DB40* pControl = nullptr;
    ~SharedPtr_14081DB40() { if (pControl) pControl->Release(); }
};
struct Record_140846080
{
    Record_140846080(Record_140846080&& tOther);   // 0x0000000140846080
};
struct Component_14081DB40
{
    Vector3_14081DB40 tFirst;               // 0x00
    Vector3_14081DB40 tSecond;              // 0x0C
    Text_14081DB40<0x9B> tName;             // 0x18
    int n0D0;                               // 0xD0
    SharedPtr_14081DB40 tShared;            // 0xD8
    Text_14081DB40<0x40> tText;             // 0xE8
    bool b140 = true;                       // 0x140
    bool b141 = false;                      // 0x141
    bool b142 = false;                      // 0x142
    bool b143 = false;                      // 0x143
    bool b144 = false;                      // 0x144
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14081DB40>
{
public:
    typedef Component_14081DB40 value_type;
    allocator() {}
    Component_14081DB40* allocate(size_t n) { return static_cast<Component_14081DB40*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14081DB40), alignof(Component_14081DB40))); }
    void deallocate(Component_14081DB40* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Component_14081DB40>>::construct<Component_14081DB40, Component_14081DB40>(std::allocator<Component_14081DB40>&, Component_14081DB40* const pWhere, Component_14081DB40&& tValue)
{
    new ((void*)pWhere) Record_140846080(reinterpret_cast<Record_140846080&&>(tValue));
}
template<> template<> Component_14081DB40* std::vector<Component_14081DB40>::_Emplace_reallocate<Component_14081DB40>(Component_14081DB40* const pWhere, Component_14081DB40&& tValue);   // 0x00000001408531A0
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

template decltype(auto)
// 0x000000014081DB40
entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, Component_14081DB40>>>::emplace<>(entt::registry& tOwner, const entt::entity nEntity);

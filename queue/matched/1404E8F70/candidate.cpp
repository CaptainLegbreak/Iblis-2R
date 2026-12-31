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

struct Item_1404E8F70 { void* aValues[2]; };
struct SharedPtr_1404D9940;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940
struct Member38_14050F630;
void sub_0000000140510310(Member38_14050F630* pTo, Member38_14050F630* pFrom);   // 0x0000000140510310

// An array with room for nRoom elements inside it.
template <int nRoom> struct Array_1404E8F70
{
    Item_1404E8F70* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    unsigned long long aBuffer[2 * nRoom];  // 0x18

    Array_1404E8F70() { nSize = 0; pData = (Item_1404E8F70*)aBuffer; nCapacity = nRoom; bLocal = 1;  }
    Array_1404E8F70(Array_1404E8F70&& t) { pData = (Item_1404E8F70*)aBuffer; nSize = 0; nCapacity = nRoom; bLocal = 1;  sub_0000000140510310((Member38_14050F630*)this, (Member38_14050F630*)&t); }
    Array_1404E8F70& operator=(Array_1404E8F70&& t);
    ~Array_1404E8F70()
    {
        sub_00000001404D9940((SharedPtr_1404D9940*)pData, (SharedPtr_1404D9940*)(pData + nSize));
        if (!bLocal)
        {
            Item_1404E8F70* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};
struct Component_1404E8F70
{
    Array_1404E8F70<4> tItems;              // 0x00
    int nValue = 0;                         // 0x58
    void* pValue = nullptr;                 // 0x60
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1404E8F70>
{
public:
    typedef Component_1404E8F70 value_type;
    allocator() {}
    Component_1404E8F70* allocate(size_t n) { return static_cast<Component_1404E8F70*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1404E8F70), alignof(Component_1404E8F70))); }
    void deallocate(Component_1404E8F70* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_1404E8F70* std::vector<Component_1404E8F70>::_Emplace_reallocate<Component_1404E8F70>(Component_1404E8F70* const pWhere, Component_1404E8F70&& tValue);   // 0x0000000140547A50
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

typedef entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, Component_1404E8F70>>> Storage_1404E8F70;
template<> template<> entt::storage_traits<entt::entity, Component_1404E8F70>::storage_type* entt::registry::assure<Component_1404E8F70>();   // 0x000000014051FE20
// iblis: differs EnTT's own name for it

template decltype(auto)
// 0x00000001404E8F70
entt::registry::get_or_emplace<Component_1404E8F70>(const entt::entity nEntity);

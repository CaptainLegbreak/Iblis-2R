// EnTT 3.6 (MIT): opens a resource and keeps a reference to it in the entity's component.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Resource_14091E930
{
    char aUnk00[0xC8];                      // 0x00
    volatile unsigned char nState;          // 0xC8, 4: loaded

    void Release();   // 0x000000014091E930
};
// A counted reference to a resource.
struct ResourceRef_140834960
{
    Resource_14091E930* p;                  // 0x00

    ResourceRef_140834960() : p(nullptr) {}
    ResourceRef_140834960(ResourceRef_140834960&& t) : p(t.p) { t.p = nullptr; }
    ~ResourceRef_140834960() { if (p) p->Release(); }
    ResourceRef_140834960& operator=(ResourceRef_140834960&& t)
    {
        if (p)
            p->Release();
        p = t.p;
        t.p = nullptr;
        return *this;
    }
};
struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
struct Manager_140834960
{
    ResourceRef_140834960 Open(const char* szPath);   // 0x0000000140834960
};
struct Array_14057EA60;
void sub_000000014057EA60(Array_14057EA60* pThis, Array_14057EA60* pOther);   // 0x000000014057EA60
struct PointerArray_1405A3410;
void sub_00000001405A3410(PointerArray_1405A3410* pArray);   // 0x00000001405A3410
struct Ref_14082D670;
struct Array_14082D670
{
    void PushBack(const Ref_14082D670& tItem);   // 0x000000014082D670
};
struct Resources_14082C4A0
{
    ResourceRef_140834960* pData;           // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage inside the object)
    char aStorage[3 * sizeof(void*)];                     // 0x18

    Resources_14082C4A0() { nCount = 0; pData = (ResourceRef_140834960*)aStorage; nCapacity = 0x8000000000000003ull; }
    Resources_14082C4A0(Resources_14082C4A0&& tOther)
    {
        nCount = 0; pData = (ResourceRef_140834960*)aStorage; nCapacity = 0x8000000000000003ull;
        sub_000000014057EA60((Array_14057EA60*)this, (Array_14057EA60*)&tOther);
    }
    Resources_14082C4A0& operator=(Resources_14082C4A0&&);
    ~Resources_14082C4A0() { sub_00000001405A3410((PointerArray_1405A3410*)this); }
    bool Contains(const ResourceRef_140834960& t) const
    {
        for (const ResourceRef_140834960* p = pData, *pEnd = pData + nCount; p != pEnd; ++p)
            if (p->p == t.p)
                return true;
        return false;
    }
};
struct Component_14082C4A0
{
    Resources_14082C4A0 tResources;         // 0x00
};
struct Text_14082C4A0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14082C4A0>
{
public:
    typedef Component_14082C4A0 value_type;
    allocator() {}
    Component_14082C4A0* allocate(size_t n) { return static_cast<Component_14082C4A0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_14082C4A0), alignof(Component_14082C4A0))); }
    void deallocate(Component_14082C4A0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_14082C4A0* std::vector<Component_14082C4A0>::_Emplace_reallocate<Component_14082C4A0>(Component_14082C4A0* const pWhere, Component_14082C4A0&& tValue);   // 0x0000000140838650
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

template<> template<> entt::storage_traits<entt::entity, Component_14082C4A0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14082C4A0>();   // 0x00000001405A8490
// iblis: differs EnTT's own name for it

// 0x000000014082C4A0
ResourceRef_140834960 sub_000000014082C4A0(entt::registry& tRegistry, const entt::entity nEntity, const Text_14082C4A0& tPath)
{
    ResourceRef_140834960 tResource;
    if (tPath.nSize != 0)
    {
        tResource = reinterpret_cast<Manager_140834960*>((char*)sub_000000014085BA30() + 0x16328)->Open(tPath.pData);
        if (tResource.p->nState != 4)
        {
            Resources_14082C4A0& t = tRegistry.get_or_emplace<Component_14082C4A0>(nEntity).tResources;
            if (!t.Contains(tResource))
                reinterpret_cast<Array_14082D670&>(t).PushBack(reinterpret_cast<const Ref_14082D670&>(tResource));
        }
    }
    return tResource;
}

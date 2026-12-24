// EnTT 3.6 (MIT): opens a resource and keeps a reference to it in the entity's component.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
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
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Resource_1408AD340
{
    char aUnk00[0xC8];                      // 0x00
    volatile unsigned char nState;          // 0xC8, 4: loaded

    void Release();   // 0x00000001408AD340
};
// A counted reference to a resource.
struct ResourceRef_1407C3820
{
    Resource_1408AD340* p;                  // 0x00

    ResourceRef_1407C3820() : p(nullptr) {}
    ResourceRef_1407C3820(ResourceRef_1407C3820&& t) : p(t.p) { t.p = nullptr; }
    ~ResourceRef_1407C3820() { if (p) p->Release(); }
    ResourceRef_1407C3820& operator=(ResourceRef_1407C3820&& t)
    {
        if (p)
            p->Release();
        p = t.p;
        t.p = nullptr;
        return *this;
    }
};
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct Manager_1407C3820
{
    ResourceRef_1407C3820 Open(const char* szPath);   // 0x00000001407C3820
};
struct Array_140510050;
void sub_0000000140510050(Array_140510050* pThis, Array_140510050* pOther);   // 0x0000000140510050
struct PointerArray_140534AE0;
void sub_0000000140534AE0(PointerArray_140534AE0* pArray);   // 0x0000000140534AE0
struct Ref_1407BC530;
struct Array_1407BC530
{
    void PushBack(const Ref_1407BC530& tItem);   // 0x00000001407BC530
};
struct Resources_1407BB360
{
    ResourceRef_1407C3820* pData;           // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage inside the object)
    char aStorage[3 * sizeof(void*)];                     // 0x18

    Resources_1407BB360() { nCount = 0; pData = (ResourceRef_1407C3820*)aStorage; nCapacity = 0x8000000000000003ull; }
    Resources_1407BB360(Resources_1407BB360&& tOther)
    {
        nCount = 0; pData = (ResourceRef_1407C3820*)aStorage; nCapacity = 0x8000000000000003ull;
        sub_0000000140510050((Array_140510050*)this, (Array_140510050*)&tOther);
    }
    Resources_1407BB360& operator=(Resources_1407BB360&&);
    ~Resources_1407BB360() { sub_0000000140534AE0((PointerArray_140534AE0*)this); }
    bool Contains(const ResourceRef_1407C3820& t) const
    {
        for (const ResourceRef_1407C3820* p = pData, *pEnd = pData + nCount; p != pEnd; ++p)
            if (p->p == t.p)
                return true;
        return false;
    }
};
struct Component_1407BB360
{
    Resources_1407BB360 tResources;         // 0x00
};
struct Text_1407BB360
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1407BB360>
{
public:
    typedef Component_1407BB360 value_type;
    allocator() {}
    Component_1407BB360* allocate(size_t n) { return static_cast<Component_1407BB360*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1407BB360), alignof(Component_1407BB360))); }
    void deallocate(Component_1407BB360* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_1407BB360* std::vector<Component_1407BB360>::_Emplace_reallocate<Component_1407BB360>(Component_1407BB360* const pWhere, Component_1407BB360&& tValue);   // 0x00000001407C7490
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

template<> template<> entt::storage_traits<entt::entity, Component_1407BB360>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1407BB360>();   // 0x0000000140539B60
// iblis: differs EnTT's own name for it

// 0x00000001407BB360
ResourceRef_1407C3820 sub_00000001407BB360(entt::registry& tRegistry, const entt::entity nEntity, const Text_1407BB360& tPath)
{
    ResourceRef_1407C3820 tResource;
    if (tPath.nSize != 0)
    {
        tResource = reinterpret_cast<Manager_1407C3820*>((char*)sub_00000001407EA880() + 0x16328)->Open(tPath.pData);
        if (tResource.p->nState != 4)
        {
            Resources_1407BB360& t = tRegistry.get_or_emplace<Component_1407BB360>(nEntity).tResources;
            if (!t.Contains(tResource))
                reinterpret_cast<Array_1407BC530&>(t).PushBack(reinterpret_cast<const Ref_1407BC530&>(tResource));
        }
    }
    return tResource;
}

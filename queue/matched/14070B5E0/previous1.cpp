// EnTT 3.6 (MIT): moves an entity from one parent's list of children to another's.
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

struct Array_14024D5D0;
void sub_000000014024D5D0(Array_14024D5D0* pThis, Array_14024D5D0* pOther);   // 0x000000014024D5D0
struct Array_1400AD4E0;
void sub_00000001400AD4E0(Array_1400AD4E0* pThis, unsigned long long nRequired);   // 0x00000001400AD4E0
struct Children_14070B5E0
{
    entt::entity* pData;                    // 0x00
    unsigned long long nCount;              // 0x08
    union
    {
        long long nRaw;                     // 0x10 (top bit: the storage inside the object)
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };
    entt::entity aStorage[4];               // 0x18

    Children_14070B5E0() { nCount = 0; pData = aStorage; nRaw = 0x8000000000000004ull; }
    Children_14070B5E0(Children_14070B5E0&& tOther)
    {
        nCount = 0; pData = aStorage; nRaw = 0x8000000000000004ull;
        sub_000000014024D5D0((Array_14024D5D0*)this, (Array_14024D5D0*)&tOther);
    }
    Children_14070B5E0& operator=(Children_14070B5E0&&);
    ~Children_14070B5E0()
    {
        if (nRaw >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
    entt::entity* begin() { return pData; }
    entt::entity* end() { return pData + nCount; }
    void PushBack(const entt::entity& tItem)
    {
        const long long nIndex = &tItem - pData;
        if (nCount == nCapacity)
            sub_00000001400AD4E0((Array_1400AD4E0*)this, nCapacity + 1);
        entt::entity* pNew = pData + nCount;
        *pNew = (unsigned long long)nIndex < nCount ? pData[nIndex] : tItem;
        ++nCount;
    }
    void Add(entt::entity nItem) { PushBack(nItem); }
    void EraseUnordered(entt::entity* p)
    {
        entt::entity* pLast = pData + nCount - 1;
        if (p != pLast)
            *p = *pLast;
        --nCount;
    }
};
struct Component_1405599C0
{
    Children_14070B5E0 tItems;              // 0x00
};
struct Moved_14070B5E0 {};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1405599C0>
{
public:
    typedef Component_1405599C0 value_type;
    allocator() {}
    Component_1405599C0* allocate(size_t n) { return static_cast<Component_1405599C0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_1405599C0), alignof(Component_1405599C0))); }
    void deallocate(Component_1405599C0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_1405599C0* std::vector<Component_1405599C0>::_Emplace_reallocate<Component_1405599C0>(Component_1405599C0* const pWhere, Component_1405599C0&& tValue);   // 0x000000014070F890
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

template<> template<> entt::storage_traits<entt::entity, Component_1405599C0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1405599C0>();   // 0x000000014058EF00
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Moved_14070B5E0>::storage_type* entt::basic_registry<entt::entity>::assure<Moved_14070B5E0>();   // 0x00000001405AABF0
// iblis: differs EnTT's own name for it
Component_1405599C0* sub_00000001405599C0(entt::registry* pRegistry, entt::entity nEntity);   // 0x00000001405599C0
// iblis: differs EnTT's registry here

struct Attachment_14070B5E0
{
    char aUnk00[0xC0];                      // 0x00
    entt::entity nParent;                   // 0xC0

    void SetParent(entt::registry& tRegistry, entt::entity nChild, entt::entity nNew);
};

// 0x000000014070B5E0
void Attachment_14070B5E0::SetParent(entt::registry& tRegistry, entt::entity nChild, entt::entity nNew)
{
    if (nParent == nNew)
        return;
    if (tRegistry.valid(nParent))
    {
        if (Component_1405599C0* pOld = sub_00000001405599C0(&tRegistry, nParent))
        {
            Children_14070B5E0& t = pOld->tItems;
            entt::entity* const pEnd = t.end();
            for (entt::entity* p = t.begin(); p != pEnd; ++p)
            {
                if (*p == nChild)
                {
                    t.EraseUnordered(p);
                    break;
                }
            }
        }
    }
    if (tRegistry.valid(nNew))
        tRegistry.get_or_emplace<Component_1405599C0>(nNew).tItems.Add(nChild);
    tRegistry.emplace_or_replace<Moved_14070B5E0>(nChild);
    nParent = nNew;
}

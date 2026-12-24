// EnTT 3.6 (MIT): moves an entity from one parent's list of children to another's.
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

struct Array_140208280;
void sub_0000000140208280(Array_140208280* pThis, Array_140208280* pOther);   // 0x0000000140208280
struct Array_14009C760;
void sub_000000014009C760(Array_14009C760* pThis, unsigned long long nRequired);   // 0x000000014009C760
struct Children_14069B910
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

    Children_14069B910() { nCount = 0; pData = aStorage; nRaw = 0x8000000000000004ull; }
    Children_14069B910(Children_14069B910&& tOther)
    {
        nCount = 0; pData = aStorage; nRaw = 0x8000000000000004ull;
        sub_0000000140208280((Array_140208280*)this, (Array_140208280*)&tOther);
    }
    Children_14069B910& operator=(Children_14069B910&&);
    ~Children_14069B910()
    {
        if (nRaw >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
    entt::entity* begin() { return pData; }
    entt::entity* end() { return pData + nCount; }
    void PushBack(const entt::entity& tItem)
    {
        const long long nIndex = &tItem - pData;
        if (nCount == nCapacity)
            sub_000000014009C760((Array_14009C760*)this, nCapacity + 1);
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
struct Component_1404EB120
{
    Children_14069B910 tItems;              // 0x00
};
struct Moved_14069B910 {};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1404EB120>
{
public:
    typedef Component_1404EB120 value_type;
    allocator() {}
    Component_1404EB120* allocate(size_t n) { return static_cast<Component_1404EB120*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1404EB120), alignof(Component_1404EB120))); }
    void deallocate(Component_1404EB120* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_1404EB120* std::vector<Component_1404EB120>::_Emplace_reallocate<Component_1404EB120>(Component_1404EB120* const pWhere, Component_1404EB120&& tValue);   // 0x000000014069FB90
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

template<> template<> entt::storage_traits<entt::entity, Component_1404EB120>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1404EB120>();   // 0x0000000140520530
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Moved_14069B910>::storage_type* entt::basic_registry<entt::entity>::assure<Moved_14069B910>();   // 0x000000014053C2C0
// iblis: differs EnTT's own name for it
Component_1404EB120* sub_00000001404EB120(entt::registry* pRegistry, entt::entity nEntity);   // 0x00000001404EB120
// iblis: differs EnTT's registry here

struct Attachment_14069B910
{
    char aUnk00[0xC0];                      // 0x00
    entt::entity nParent;                   // 0xC0

    void SetParent(entt::registry& tRegistry, entt::entity nChild, entt::entity nNew);
};

// 0x000000014069B910
void Attachment_14069B910::SetParent(entt::registry& tRegistry, entt::entity nChild, entt::entity nNew)
{
    if (nParent == nNew)
        return;
    if (tRegistry.valid(nParent))
    {
        if (Component_1404EB120* pOld = sub_00000001404EB120(&tRegistry, nParent))
        {
            Children_14069B910& t = pOld->tItems;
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
        tRegistry.get_or_emplace<Component_1404EB120>(nNew).tItems.Add(nChild);
    tRegistry.emplace_or_replace<Moved_14069B910>(nChild);
    nParent = nNew;
}

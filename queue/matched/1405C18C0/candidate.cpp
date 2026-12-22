// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <vector>
#include <atomic>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140237810;
struct StringView_140237810;
String_140237810* sub_0000000140237810(String_140237810* pString, const StringView_140237810* pSource);   // 0x0000000140237810

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0(const Inner_14051EDB0& tOther) { sub_0000000140237810((String_140237810*)this, (const StringView_140237810*)&tOther); }
    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    ~Inner_14051EDB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector3_1405C18C0 { float x, y, z; };

struct Component_1405C18C0
{
    Inner_14051EDB0 tName;                  // 0x00
    int nValue58;                           // 0x58
    Vector3_1405C18C0 tValue5C;             // 0x5C
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
template<> template<> Component_1405C18C0* std::vector<Component_1405C18C0>::_Emplace_reallocate<Component_1405C18C0>(Component_1405C18C0* const pWhere, Component_1405C18C0&& tValue);   // 0x00000001405C0370

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1405C18C0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1405C18C0> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1405C18C0& tComponent)
    {
        tInstances.push_back(Component_1405C18C0(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_1405A4C70;
struct Registry_1405A4C70
{
    Pool_1405A4C70& Assure();   // 0x00000001405A4C70
};

struct Entry_1405C18C0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1405C18C0
{
    void* pUnk00;                           // 0x00
    Registry_1405A4C70* pRegistry;          // 0x08
    Entry_1405C18C0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1405C18C0* End() const { return pEntries + nEntries; }
};

struct Span_1405C18C0
{
    Entry_1405C18C0* pData;
    unsigned long long nSize;
    Entry_1405C18C0* begin() const { return pData; }
    Entry_1405C18C0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1405C18C0* Circular(Entry_1405C18C0* pBegin, Entry_1405C18C0* pEnd, Entry_1405C18C0* const& pHint, int nKey, const Table_1405C18C0* pTable)
{
    Entry_1405C18C0* p = pHint;
    do
    {
        if (p == pEnd)
        {
            p = pBegin;
            while (p != pHint)
            {
                if (p->nKey == nKey)
                    return p;
                ++p;
            }
            return pTable->End();
        }
        if (p->nKey == nKey)
            break;
        ++p;
    } while (true);
    return p;
}

// What each call of the visitor shares: the table, and where its last search ended.
struct Visit_1405C18C0
{
    Table_1405C18C0* pTable;                // 0x00
    Entry_1405C18C0** ppHint;               // 0x08

    void Visit(const int& nKey, const Component_1405C18C0& tComponent) const;
};

// Gives the component to the entity the key stands for.
// 0x00000001405C18C0
void Visit_1405C18C0::Visit(const int& nKey, const Component_1405C18C0& tComponent) const
{
    const Table_1405C18C0* const& p = pTable;
    const Span_1405C18C0& t = reinterpret_cast<const Span_1405C18C0&>(p->pEntries);
    int nWanted; Entry_1405C18C0* pHint; nWanted = nKey; pHint = *ppHint;
    Entry_1405C18C0* pEntry = Circular(t.begin(), t.end(), pHint, nWanted, p);
    if (pEntry != t.end())
    {
        Registry_1405A4C70* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        reinterpret_cast<Storage_1405C18C0&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
        *ppHint = pEntry;
    }
}

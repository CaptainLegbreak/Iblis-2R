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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1401F2B60;
struct StringView_1401F2B60;
String_1401F2B60* sub_00000001401F2B60(String_1401F2B60* pString, const StringView_1401F2B60* pSource);   // 0x00000001401F2B60

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(const Inner_1404B0A80& tOther) { sub_00000001401F2B60((String_1401F2B60*)this, (const StringView_1401F2B60*)&tOther); }
    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    ~Inner_1404B0A80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector3_140552DB0 { float x, y, z; };

struct Component_140552DB0
{
    Inner_1404B0A80 tName;                  // 0x00
    int nValue58;                           // 0x58
    Vector3_140552DB0 tValue5C;             // 0x5C
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
template<> template<> Component_140552DB0* std::vector<Component_140552DB0>::_Emplace_reallocate<Component_140552DB0>(Component_140552DB0* const pWhere, Component_140552DB0&& tValue);   // 0x0000000140551900

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_140552DB0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_140552DB0> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_140552DB0& tComponent)
    {
        tInstances.push_back(Component_140552DB0(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_140536340;
struct Registry_140536340
{
    Pool_140536340& Assure();   // 0x0000000140536340
};

struct Entry_140552DB0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_140552DB0
{
    void* pUnk00;                           // 0x00
    Registry_140536340* pRegistry;          // 0x08
    Entry_140552DB0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_140552DB0* End() const { return pEntries + nEntries; }
};

struct Span_140552DB0
{
    Entry_140552DB0* pData;
    unsigned long long nSize;
    Entry_140552DB0* begin() const { return pData; }
    Entry_140552DB0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140552DB0* Circular(Entry_140552DB0* pBegin, Entry_140552DB0* pEnd, Entry_140552DB0* const& pHint, int nKey, const Table_140552DB0* pTable)
{
    Entry_140552DB0* p = pHint;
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
struct Visit_140552DB0
{
    Table_140552DB0* pTable;                // 0x00
    Entry_140552DB0** ppHint;               // 0x08

    void Visit(const int& nKey, const Component_140552DB0& tComponent) const;
};

// Gives the component to the entity the key stands for.
// 0x0000000140552DB0
void Visit_140552DB0::Visit(const int& nKey, const Component_140552DB0& tComponent) const
{
    const Table_140552DB0* const& p = pTable;
    const Span_140552DB0& t = reinterpret_cast<const Span_140552DB0&>(p->pEntries);
    int nWanted; Entry_140552DB0* pHint; nWanted = nKey; pHint = *ppHint;
    Entry_140552DB0* pEntry = Circular(t.begin(), t.end(), pHint, nWanted, p);
    if (pEntry != t.end())
    {
        Registry_140536340* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        reinterpret_cast<Storage_140552DB0&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
        *ppHint = pEntry;
    }
}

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

struct Vector3_14054E4C0 { float x, y, z; };

struct Component_14054E4C0
{
    Inner_1404B0A80 tName;                  // 0x00
    int nValue58;                           // 0x58
    Vector3_14054E4C0 tValue5C;             // 0x5C
    bool bValue68;                          // 0x68
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
template<> template<> Component_14054E4C0* std::vector<Component_14054E4C0>::_Emplace_reallocate<Component_14054E4C0>(Component_14054E4C0* const pWhere, Component_14054E4C0&& tValue);   // 0x0000000140551D80

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14054E4C0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14054E4C0> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14054E4C0& tComponent)
    {
        tInstances.push_back(Component_14054E4C0(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_140523940;
struct Registry_140523940
{
    Pool_140523940& sub_0000000140520740();   // 0x0000000140520740
};

struct Entry_14054E4C0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14054E4C0
{
    void* pUnk00;                           // 0x00
    Registry_140523940* pRegistry;          // 0x08
    Entry_14054E4C0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14054E4C0* End() const { return pEntries + nEntries; }
};

struct Span_14054E4C0
{
    Entry_14054E4C0* pData;
    unsigned long long nSize;
    Entry_14054E4C0* begin() const { return pData; }
    Entry_14054E4C0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14054E4C0* Circular(Entry_14054E4C0* pBegin, Entry_14054E4C0* pEnd, Entry_14054E4C0* pHint, int nKey, const Table_14054E4C0* pTable)
{
    Entry_14054E4C0* p = pHint;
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
struct Visit_14054E4C0
{
    Table_14054E4C0* pTable;                // 0x00
    Entry_14054E4C0** ppHint;               // 0x08

    void Visit(int nKey, const Component_14054E4C0& tComponent) const;
};

// Gives the component to the entity the key stands for.
// 0x000000014054E4C0
void Visit_14054E4C0::Visit(int nKey, const Component_14054E4C0& tComponent) const
{
    Table_14054E4C0* p = pTable;
    const Span_14054E4C0& t = reinterpret_cast<const Span_14054E4C0&>(p->pEntries);
    Entry_14054E4C0* const pHint = *ppHint;
    Entry_14054E4C0* pEntry = Circular(t.begin(), t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        Registry_140523940* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        reinterpret_cast<Storage_14054E4C0&>(pRegistry->sub_0000000140520740()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
        *ppHint = pEntry;
    }
}

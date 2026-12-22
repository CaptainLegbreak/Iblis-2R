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

struct Vector3_1405BCF90 { float x, y, z; };

struct Component_1405BCF90
{
    Inner_14051EDB0 tName;                  // 0x00
    int nValue58;                           // 0x58
    Vector3_1405BCF90 tValue5C;             // 0x5C
    bool bValue68;                          // 0x68
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
template<> template<> Component_1405BCF90* std::vector<Component_1405BCF90>::_Emplace_reallocate<Component_1405BCF90>(Component_1405BCF90* const pWhere, Component_1405BCF90&& tValue);   // 0x00000001405C07F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1405BCF90 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1405BCF90> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1405BCF90& tComponent)
    {
        tInstances.push_back(Component_1405BCF90(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_1405922D0;
struct Registry_1405922D0
{
    Pool_1405922D0& sub_000000014058F110();   // 0x000000014058F110
};

struct Entry_1405BCF90
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1405BCF90
{
    void* pUnk00;                           // 0x00
    Registry_1405922D0* pRegistry;          // 0x08
    Entry_1405BCF90* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1405BCF90* End() const { return pEntries + nEntries; }
};

struct Span_1405BCF90
{
    Entry_1405BCF90* pData;
    unsigned long long nSize;
    Entry_1405BCF90* begin() const { return pData; }
    Entry_1405BCF90* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1405BCF90* Circular(Entry_1405BCF90* pBegin, Entry_1405BCF90* pEnd, Entry_1405BCF90* pHint, int nKey, const Table_1405BCF90* pTable)
{
    Entry_1405BCF90* p = pHint;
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
struct Visit_1405BCF90
{
    Table_1405BCF90* pTable;                // 0x00
    Entry_1405BCF90** ppHint;               // 0x08

    void Visit(int nKey, const Component_1405BCF90& tComponent) const;
};

// Gives the component to the entity the key stands for.
// 0x00000001405BCF90
void Visit_1405BCF90::Visit(int nKey, const Component_1405BCF90& tComponent) const
{
    Table_1405BCF90* p = pTable;
    const Span_1405BCF90& t = reinterpret_cast<const Span_1405BCF90&>(p->pEntries);
    Entry_1405BCF90* const pHint = *ppHint;
    Entry_1405BCF90* pEntry = Circular(t.begin(), t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        Registry_1405922D0* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        reinterpret_cast<Storage_1405BCF90&>(pRegistry->sub_000000014058F110()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
        *ppHint = pEntry;
    }
}

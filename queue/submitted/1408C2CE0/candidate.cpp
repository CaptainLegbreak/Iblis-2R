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
void sub_000000014091C340(void* pItem);   // 0x000000014091C340
// iblis: differs releases the object it is given; the caller passes it in rcx
void sub_000000014084CCB0(void*); // 0x000000014084CCB0

struct String_1408C5A50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative while the text is inline)
    char aBuffer[0xA0];                     // 0x18

    ~String_1408C5A50()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct SharedRef_1408C5A50
{
    void* p;

    ~SharedRef_1408C5A50()
    {
        if (p)
            sub_000000014084CCB0(p);
    }
};

struct LinkedRef_1408C5A50
{
    void* p;

    ~LinkedRef_1408C5A50()
    {
        if (p)
            sub_000000014091C340(p);
    }
};

// The same object by its verified move constructor's name: a copy and a move constructor of one class can't both be marked.
struct Object_1405A1DF0
{
    char aData[0x1E8];
    Object_1405A1DF0(Object_1405A1DF0&& tOther);   // 0x00000001405A1DF0
};

struct Object_1408C5A50
{
    int aValues[0x44];                      // 0x000
    String_1408C5A50 tName;                 // 0x110
    SharedRef_1408C5A50 tShared;            // 0x1C8
    int n1D0;                               // 0x1D0
    int n1D4;                               // 0x1D4
    int n1D8;                               // 0x1D8
    int n1DC;                               // 0x1DC
    LinkedRef_1408C5A50 tLinked;            // 0x1E0

    Object_1408C5A50(const Object_1408C5A50& tOther);   // 0x00000001408C5A50
    Object_1408C5A50(Object_1408C5A50&& tOther) { new (this) Object_1405A1DF0(reinterpret_cast<Object_1405A1DF0&&>(tOther)); }
};
typedef Object_1408C5A50 Component_1408C2CE0;

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
template<> template<> Component_1408C2CE0* std::vector<Component_1408C2CE0>::_Emplace_reallocate<Object_1408C5A50>(Component_1408C2CE0* const pWhere, Component_1408C2CE0&& tValue);   // 0x00000001408C9430

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1408C2CE0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1408C2CE0> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1408C2CE0& tComponent)
    {
        tInstances.push_back(Component_1408C2CE0(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_1405A88B0;
struct Registry_1405A88B0
{
    Pool_1405A88B0& Assure();   // 0x00000001405A88B0
};

struct Entry_1408C2CE0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1408C2CE0
{
    void* pUnk00;                           // 0x00
    Registry_1405A88B0* pRegistry;          // 0x08
    Entry_1408C2CE0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1408C2CE0* End() const { return pEntries + nEntries; }
};

struct Span_1408C2CE0
{
    Entry_1408C2CE0* pData;
    unsigned long long nSize;
    Entry_1408C2CE0* begin() const { return pData; }
    Entry_1408C2CE0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1408C2CE0* Circular(Entry_1408C2CE0* pBegin, Entry_1408C2CE0* pEnd, Entry_1408C2CE0* pHint, int nKey, const Table_1408C2CE0* pTable)
{
    Entry_1408C2CE0* p = pHint;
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
struct Visit_1408C2CE0
{
    Table_1408C2CE0* pTable;                // 0x00
    Entry_1408C2CE0** ppHint;               // 0x08

    void Visit(int nKey, const Component_1408C2CE0& tComponent) const;
};

// Gives the component to the entity the key stands for.
// 0x00000001408C2CE0
void Visit_1408C2CE0::Visit(int nKey, const Component_1408C2CE0& tComponent) const
{
    Table_1408C2CE0* p = pTable;
    const Span_1408C2CE0& t = reinterpret_cast<const Span_1408C2CE0&>(p->pEntries);
    Entry_1408C2CE0* const pHint = *ppHint;
    Entry_1408C2CE0* pEntry = Circular(t.begin(), t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        Registry_1405A88B0* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        reinterpret_cast<Storage_1408C2CE0&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
        *ppHint = pEntry;
    }
}

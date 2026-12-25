// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>
#include <new>

enum class Entity : unsigned int {};

struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Array_140694450;
void sub_0000000140694450(Array_140694450* pThis);   // 0x0000000140694450
struct Node_1406963B0;
struct Nodes_140693D90
{
    Node_1406963B0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Nodes_140693D90() : pData(nullptr), nSize(0)
    {
        nCapacity = 0;
        bNotOwned = 0;
    }
    ~Nodes_140693D90() { sub_0000000140694450(reinterpret_cast<Array_140694450*>(this)); }
    __forceinline void Reserve(unsigned long long nRequired);
    __forceinline Node_1406963B0& Add();
};
// An entity and those that hang below it.
struct Node_1406963B0
{
    unsigned int nKey;                      // 0x00
    Nodes_140693D90 tChildren;              // 0x08

    Node_1406963B0() = default;
    Node_1406963B0(Node_1406963B0&& tOther);   // 0x00000001406963B0
};
__forceinline void Nodes_140693D90::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        Registry_14066C7B0* const pAllocator = sub_000000014066C7B0();
        void* (*pfnAlloc)(Registry_14066C7B0*, unsigned long long, unsigned long long) =
            (void* (*)(Registry_14066C7B0*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Node_1406963B0* const pNew = static_cast<Node_1406963B0*>(pfnAlloc(pAllocator, nNew * sizeof(Node_1406963B0), 8));
        Node_1406963B0* pDest = pNew;
        for (Node_1406963B0 *p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            new (pDest) Node_1406963B0(static_cast<Node_1406963B0&&>(*p));
        for (Node_1406963B0 *pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
            p->~Node_1406963B0();
        if (!bNotOwned)
        {
            Node_1406963B0* const pOld = pData;
            sub_000000014066C7B0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
__forceinline Node_1406963B0& Nodes_140693D90::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Node_1406963B0* const pNew = new (pData + nSize) Node_1406963B0();
    ++nSize;
    return *pNew;
}

struct List_140693D90;
struct Component_1405388D0
{
    const List_140693D90* pList;            // 0x00
    void* p08;                              // 0x08
};
using Pool_1405388D0 = entt::basic_storage<Entity, Component_1405388D0>;
struct Registry_1405388D0
{
    __forceinline Component_1405388D0* TryGet(const Entity n)
    {
        Pool_1405388D0* const p = &Assure();
        return p->contains(n) ? &p->get(n) : nullptr;
    }
    Pool_1405388D0& Assure();   // 0x00000001405388D0
};
struct List_140693D90
{
    void* p00;                              // 0x00
    Registry_1405388D0* pRegistry;          // 0x08
    const Entity* pEntities;                // 0x10
    unsigned long long nEntities;           // 0x18

    const Entity* begin() const { return pEntities; }
    const Entity* end() const { return pEntities + nEntities; }
};

// Lists the entities that have the component, and below each the ones of its own list.
// 0x0000000140693D90
void sub_0000000140693D90(Nodes_140693D90* pNodes, const List_140693D90* pList)
{
    for (const Entity nEntity : *pList)
    {
        if (const Component_1405388D0* const pComponent = pList->pRegistry->TryGet(nEntity))
        {
            Node_1406963B0& tNode = pNodes->Add();
            tNode.nKey = static_cast<unsigned int>(nEntity);
            if (pComponent->pList)
                sub_0000000140693D90(&tNode.tChildren, pComponent->pList);
        }
    }
}

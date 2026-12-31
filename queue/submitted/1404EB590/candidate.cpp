// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <tuple>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960
struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_0000000140077380
{
    Node_0000000140077380* pNext;           // 0x00
    StringView_0000000140077380 tKey;       // 0x08
    unsigned short nValue;                  // 0x18
};
Node_0000000140077380* sub_0000000140077380(void* pTable, Node_0000000140077380* pBefore, const StringView_0000000140077380* pKey);   // 0x0000000140077380

// The layers that shapes can be on, by name.
struct LayerMap_1405A66C0
{
    unsigned long long nBucketCount;        // 0x00
    Node_0000000140077380** ppBuckets;      // 0x08

    __forceinline Node_0000000140077380* Find(const StringView_0000000140077380& tKey) const
    {
        Node_0000000140077380** const pp = ppBuckets;
        if (!pp)
            return nullptr;
        // the callee never reads its first argument, and this caller gives none
        unsigned long long n = sub_000000014005F960(tKey.pData, tKey.nSize);
        n &= nBucketCount - 1;
        return sub_0000000140077380(nullptr, reinterpret_cast<Node_0000000140077380*>(&pp[n]), &tKey)->pNext;
    }
};
struct Registry_1405A66C0
{
    char a00[0x20];
    LayerMap_1405A66C0 tLayers;             // 0x20

    template<int N> __forceinline unsigned short GetMask(const char (&szName)[N]) const
    {
        StringView_0000000140077380 tName;
        tName.pData = szName;
        tName.nSize = N - 1;
        unsigned short n = 0;
        if (const Node_0000000140077380* const pNode = tLayers.Find(tName))
            n = pNode->nValue;
        return n;
    }
};
Registry_1405A66C0* sub_00000001405A66C0();   // 0x00000001405A66C0
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct Shape_1404EB590
{
    char a00[0x40];
    unsigned short nLayers;                 // 0x40
};
struct Component_14053EFE0
{
    char a00[0x50];
    Shape_1404EB590** pData;                // 0x50
    unsigned long long nSize;               // 0x58
    char a60[0x20];

    Shape_1404EB590* const* begin() const { return pData; }
    Shape_1404EB590* const* end() const { return pData + nSize; }

    __forceinline unsigned short GetLayers() const
    {
        unsigned short n = 0;
        for (const Shape_1404EB590* pShape : *this)
            n |= pShape->nLayers;
        return n;
    }
};
struct Component_14051F5E0
{
    char a00[0x38];
};
template<> template<> entt::storage_traits<entt::entity, Component_14053EFE0>::storage_type* entt::registry::assure<Component_14053EFE0>();   // 0x000000014053EFE0
template<> template<> entt::storage_traits<entt::entity, Component_14051F5E0>::storage_type* entt::registry::assure<Component_14051F5E0>();   // 0x000000014051F5E0
unsigned long long sub_0000000140520950(entt::registry* pRegistry);   // 0x0000000140520950
// iblis: differs EnTT's own size<Component>()

struct Visit_1404EB590
{
    bool& bFloor;                           // 0x00
    entt::registry*& pRegistry;             // 0x08
    void* pOwner;                           // 0x10

    void operator()(const entt::entity nEntity, Component_14051F5E0& tComponent) const;   // 0x00000001404EB7B0
};
namespace std
{
// non-original: std::apply for this visitor, only to have it inlined as the original has it.
__forceinline void apply(Visit_1404EB590& tVisit, const tuple<const entt::entity&, Component_14051F5E0&>& tPack)
{
    tVisit(get<0>(tPack), get<1>(tPack));
}
}

class Owner_1404EB590
{
public:
    void sub_00000001404EB590();
};

// Looks whether any shape is on the "floor" layer, then lets the visitor go over the components that wait for that.
// 0x00000001404EB590
void Owner_1404EB590::sub_00000001404EB590()
{
    entt::registry* pRegistry = static_cast<entt::registry*>(sub_000000014066B4D0());
    bool bFloor = false;
    const unsigned short nFloor = sub_00000001405A66C0()->GetMask("floor");
    const unsigned long long n = sub_0000000140520950(pRegistry);
    const Component_14053EFE0* p = pRegistry->raw<Component_14053EFE0>();
    const Component_14053EFE0* const pLast = p + n;
    while (p != pLast)
    {
        if (p->GetLayers() & nFloor)
        {
            bFloor = true;
            break;
        }
        ++p;
    }
    pRegistry->view<Component_14051F5E0>().each(Visit_1404EB590{ bFloor, pRegistry, this });
}

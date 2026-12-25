// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>
#include <new>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned long long n);
extern "C" unsigned long long __cdecl strlen(const char* s);

enum class Entity : unsigned int {};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The shared, reference-counted body of a string: count, length, capacity, then the characters.
struct StringRep_14050C8D0
{
    volatile long nRefs;                    // 0x00
    char pad04[4];
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aText[1];                          // 0x18
};
extern StringRep_14050C8D0 g_0000000141C3CFE0;   // 0x0000000141C3CFE0

struct SharedString_1408BD400
{
    StringRep_14050C8D0* pRep;              // 0x00

    __forceinline SharedString_1408BD400(const char* szText)
    {
        const unsigned long long nLength = strlen(szText);
        if (nLength == 0)
        {
            _InterlockedIncrement(&g_0000000141C3CFE0.nRefs);
            pRep = &g_0000000141C3CFE0;
        }
        else
        {
            StringRep_14050C8D0* const pNew = static_cast<StringRep_14050C8D0*>(sub_0000000140B3AC60()->Allocate(nLength + 0x19, 0x10));
            pNew->nLength = nLength;
            pNew->nCapacity = nLength;
            pNew->nRefs = 1;
            pRep = pNew;
            memcpy(pNew->aText, szText, nLength);
            pNew->aText[nLength] = 0;
            pNew->nLength = nLength;
        }
    }
    SharedString_1408BD400(const SharedString_1408BD400&);
    __forceinline ~SharedString_1408BD400()
    {
        if (_InterlockedExchangeAdd(&pRep->nRefs, -1) - 1 <= 0)
            sub_0000000140B3AC60()->Free(pRep);
    }
};

struct Component_14051E340
{
    int nIndex;                             // 0x00
};
using Pool_14051E340 = entt::basic_storage<Entity, Component_14051E340>;
struct Registry_14051E340
{
    char a00[0x30];
    const Entity* pEntities;                // 0x30
    const Entity* pEntitiesEnd;             // 0x38
    unsigned long long Size() const { return pEntitiesEnd - pEntities; }
    bool IsValid(const Entity n) const { const unsigned long long nPos = static_cast<unsigned int>(n) & 0xFFFFF; return nPos < Size() && pEntities[nPos] == n; }

    __forceinline Component_14051E340* TryGet(const Entity n)
    {
        Pool_14051E340* const p = &Assure();
        return p->contains(n) ? &p->get(n) : nullptr;
    }
    Pool_14051E340& Assure();   // 0x000000014051E340
};
struct World_1408BD400
{
    Registry_14051E340* pRegistry;          // 0x00
};
struct Owner_1408BD400
{
    char a00[0xC0];
    Entity nEntity;                         // 0xC0
};
struct Variant_1408BD400
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};
struct Node_1408BC4F0;
extern const char g_000000014166F798[];   // 0x000000014166F798, "ColorVariantIndex"
__declspec(noalias) void sub_00000001408E0E50(Node_1408BC4F0* pNode, const SharedString_1408BD400& tName, int nValue);   // 0x00000001408E0E50

static __forceinline void SetColorVariant(Node_1408BC4F0* pNode, int nValue)
{
    sub_00000001408E0E50(pNode, SharedString_1408BD400(g_000000014166F798), nValue);
}
// Sets the sound's color variant: the entity's own one when it has any, else what the event asks for.
// 0x00000001408BD400
void sub_00000001408BD400(World_1408BD400* const* ppWorld, void* pUnused, Node_1408BC4F0* const* ppNode, const Variant_1408BD400* pVariant, const Owner_1408BD400* pOwner)
{
    if (!pVariant->p00)
        return;
    int nValue = pVariant->n0C;
    if (nValue == 0) nValue = pVariant->n08;
    Registry_14051E340* const pRegistry = (*ppWorld)->pRegistry;
    const Entity nEntity = pOwner->nEntity;
    if (pRegistry->IsValid(nEntity)) {
        const Component_14051E340* const p = pRegistry->TryGet(nEntity);
        if (p && p->nIndex != 0) nValue = p->nIndex + 0x25;
    }
    SetColorVariant(*ppNode, nValue);
}

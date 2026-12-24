// iblis: std:c++17
#include <cstdint>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

// The three components that each keep the settings below in use.
struct Component_140696650 { char a[4]; };
struct Component_1405C8AC0 { char a[4]; };
struct Component_1405C8A00 { char a[4]; };
int sub_0000000140696650();   // 0x0000000140696650
int sub_00000001405C8AC0();   // 0x00000001405C8AC0
int sub_00000001405C8A00();   // 0x00000001405C8A00
template<> inline entt::id_type entt::type_seq<Component_140696650>::value() ENTT_NOEXCEPT { return sub_0000000140696650(); }
template<> inline entt::id_type entt::type_seq<Component_1405C8AC0>::value() ENTT_NOEXCEPT { return sub_00000001405C8AC0(); }
template<> inline entt::id_type entt::type_seq<Component_1405C8A00>::value() ENTT_NOEXCEPT { return sub_00000001405C8A00(); }

struct Component_1407C5930
{
    char* pName;                               // 0x00
    unsigned long long nNameSize;              // 0x08
    char a10[0xA8];
    int nFieldB8;                              // 0xB8
    int nFieldBC;                              // 0xBC
    int nFieldC0;                              // 0xC0
    bool bFieldC4;                             // 0xC4
    bool bFieldC5;                             // 0xC5
    bool bFieldC6;                             // 0xC6
};
struct Component_1407B9970
{
    char aName[0x9C];                          // 0x00
    int n9C;                                   // 0x9C
    int nA0;                                   // 0xA0
    int nA4;                                   // 0xA4
    bool bA8;                                  // 0xA8
    bool bA9;                                  // 0xA9
    short nAA;                                 // 0xAA
    bool bAC;                                  // 0xAC
};
struct Registries_1407B9FF0
{
    const entt::registry* pFrom;               // 0x00
    entt::registry* pTo;                       // 0x08
};
struct Context_1407C5930
{
    Registries_1407B9FF0* pRegistries;         // 0x00
};
void sub_00000001407B9760(Component_1407B9970* pComponent, const entt::entity nEntity, entt::registry* pRegistry);   // 0x00000001407B9760

// Fills in the new component from the old one, and starts it at once when the old entity has one of three other components.
// 0x00000001407B9FF0
bool sub_00000001407B9FF0(Context_1407C5930* pContext, const entt::entity nKey, const entt::entity nEntity, const Component_1407C5930& tFrom, Component_1407B9970* pTo)
{
    memcpy(pTo->aName, tFrom.pName, tFrom.nNameSize + 1);
    pTo->n9C = tFrom.nFieldB8;
    pTo->nA0 = tFrom.nFieldBC;
    pTo->nA4 = tFrom.nFieldC0;
    pTo->bAC = tFrom.bFieldC4;
    pTo->bA8 = tFrom.bFieldC5;
    pTo->bA9 = tFrom.bFieldC6;
    if (std::as_const(*pContext->pRegistries->pFrom).has<Component_140696650>(nKey) || std::as_const(*pContext->pRegistries->pFrom).has<Component_1405C8AC0>(nKey) || std::as_const(*pContext->pRegistries->pFrom).has<Component_1405C8A00>(nKey))
        sub_00000001407B9760(pTo, nEntity, pContext->pRegistries->pTo);
    return true;
}

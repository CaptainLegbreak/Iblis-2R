// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct D2UnitStrc
{
    int nUnitType;                          // 0x000
    unsigned int nClassId;                  // 0x004
    char pad008[0x1B5];
    unsigned char nVersion;                 // 0x1BD
};
struct D2TxtRecord_0000000140254330
{
    char pad000[0x127];
    unsigned char nFlags;                   // 0x127
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
void* sub_00000001400E9820(unsigned int nPlayer);   // 0x00000001400E9820
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char nVersion, unsigned int nClassId);   // 0x0000000140254330

// How strongly an entity's highlight shows.
struct Highlight_14051E550
{
    float fAmount;                          // 0x00
};
template<> template<> entt::storage_traits<entt::entity, Highlight_14051E550>::storage_type* entt::registry::assure<Highlight_14051E550>();   // 0x000000014051E550

struct World_140505B80
{
    char pad00[0x70];
    entt::registry* pRegistry;              // 0x70
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

class UnitTranslationLayer
{
public:
    void sub_00000001404DD6A0(entt::registry*& pRegistry, entt::entity nEntity);   // 0x00000001404DD6A0
    void sub_00000001404F5B60(D2UnitStrc* pUnit, entt::registry*& pRegistry);   // 0x00000001404F5B60
    void sub_0000000140505B80();
};

// Whether pUnit is the unit that the player points at; objects that the data marks are not taken.
inline bool IsSelected(D2UnitStrc* pUnit)
{
    D2UnitStrc* pSelected = static_cast<D2UnitStrc*>(sub_00000001400E9820(g_PlayerIndex));
    if (pSelected && pSelected->nUnitType == 2 && sub_0000000140254330(pUnit->nVersion, pSelected->nClassId)->nFlags & 0x80)
        return false;
    return pSelected == pUnit;
}

// Takes the highlight off everything that had it, then puts it on the unit that the player points at.
// 0x0000000140505B80
void UnitTranslationLayer::sub_0000000140505B80()
{
    entt::registry*& pRegistry = static_cast<World_140505B80*>(sub_000000014066B4D0())->pRegistry;
    for (auto&& [nEntity, tHighlight] : pRegistry->view<Highlight_14051E550>().each())
    {
        if (tHighlight.fAmount != 0.0f)
            sub_00000001404DD6A0(pRegistry, nEntity);
        tHighlight.fAmount = 0.0f;
    }
    D2UnitStrc* pUnit = static_cast<D2UnitStrc*>(sub_00000001400E9820(g_PlayerIndex));
    if (pUnit && IsSelected(pUnit))
        sub_00000001404F5B60(pUnit, pRegistry);
}

// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each with the visitor that ends the effects that are to stop.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <tuple>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Name_1408C3B80
{
    void* p00;                              // 0x00
    const char* szName;                     // 0x08
};
struct Playback_1408C3B80
{
    char a00[0x38];
    unsigned int n38;                                // 0x38, its top bit tells that it has ended
    unsigned int HasEnded() const { return n38 >> 31; }
};
// One playing effect.
struct Instance_1408C3B80
{
    void* p00;                              // 0x00
    Name_1408C3B80* pName;                  // 0x08
    Playback_1408C3B80* pPlayback;          // 0x10
    bool b18;                               // 0x18

    bool IsAlive() const { if (pPlayback) return pPlayback->HasEnded() == 0; return b18; }
};
struct Component_1404DD2E0
{
    Instance_1408C3B80* pInstance;          // 0x00
    char a08[0x18];
    int nKill;                              // 0x20
    float fTimer;                           // 0x24
    bool bKeepEntity;                       // 0x28
    char a29[7];

    void Reset();   // 0x0000000140894290
};
template<> template<> entt::storage_traits<entt::entity, Component_1404DD2E0>::storage_type* entt::registry::assure<Component_1404DD2E0>();   // 0x00000001404DA110
template<> void entt::registry::remove_all(const entt::entity nEntity);   // 0x00000001404C5100
// iblis: differs EnTT's own name for it
template<> void entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, Component_1404DD2E0>>>::remove(entt::registry& tRegistry, const entt::entity nEntity);   // 0x000000014052DA40
// iblis: differs EnTT's own name for it

// Counts the time of an effect that is to stop; takes it out once it has ended, or after 25 seconds whatever it does.
struct Visit_1408C3B80
{
    entt::registry* pRegistry;              // 0x00
    float fStep;                            // 0x08

    __forceinline void operator()(const entt::entity nEntity, Component_1404DD2E0& tEffect) const
    {
        if (!tEffect.nKill)
            return;
        if (tEffect.fTimer >= 0.0f)
            tEffect.fTimer += fStep;
        if (tEffect.nKill == 1)
            return;
        if (!tEffect.pInstance->IsAlive() || tEffect.fTimer > 25.0f)
        {
            if (tEffect.fTimer > 25.0f)
                sub_0000000140B57020("Vfx", 4, "<>", 0, "Force stopping instance of: %s", tEffect.pInstance->pName->szName);
            tEffect.Reset();
            if (tEffect.bKeepEntity)
                pRegistry->remove<Component_1404DD2E0>(nEntity);
            else
                pRegistry->destroy(nEntity);
        }
    }
};

// non-original: std::apply for this visitor, only to have it inlined as the original has it.
namespace std
{
__forceinline void apply(Visit_1408C3B80& tVisit, const tuple<const entt::entity&, Component_1404DD2E0&>& tPack)
{
    tVisit(get<0>(tPack), get<1>(tPack));
}
}

// 0x00000001408C3B80
template void entt::basic_view<entt::entity, entt::exclude_t<>, Component_1404DD2E0>::each<Visit_1408C3B80>(Visit_1408C3B80) const;

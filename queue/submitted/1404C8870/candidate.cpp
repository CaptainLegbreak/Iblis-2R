// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each with the visitor that counts down the time an entity has left.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <new>
#include <tuple>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct World_14058D910;
World_14058D910* sub_000000014066B4D0();   // 0x000000014066B4D0
// iblis: differs the world, whose registry it holds
struct Command_14058D910;
void sub_000000014066BB30(World_14058D910* pWorld, unsigned int nEntity, Command_14058D910* pCommand, int nFlags);   // 0x000000014066BB30
extern void* g_000000014164C068[];   // 0x000000014164C068

// A command that takes an entity out of the registry.
struct Handler_1404C8870
{
    void** pVtbl;                           // 0x00

    Handler_1404C8870() : pVtbl(g_000000014164C068) {}
};
struct Storage_1404C8870
{
    unsigned long long aStorage[8];
    bool bHeld;                             // 0x40
};
struct Command_1404C8870 : Storage_1404C8870
{
    Command_1404C8870() : Storage_1404C8870() { new (aStorage) Handler_1404C8870(); bHeld = true; }
    ~Command_1404C8870()
    {
        if (bHeld)
            ((void (*)(void*, int))(*(void***)aStorage)[0])(aStorage, 0);
    }
};

// How long an entity still lives.
struct Lifetime_1404C8870
{
    float fSeconds;                         // 0x00
    bool bRemoved;                          // 0x04
};
// How strongly an effect shows.
struct Fade_1404C8870
{
    float f00;                              // 0x00
    float f04;                              // 0x04
    float f08;                              // 0x08
    char a0C[0xC];
    int n18;                                // 0x18
    char a1C[0x10];
};
struct Registry_1404C7860
{
    entt::storage<Fade_1404C8870>& Assure();   // 0x00000001404C7860
};
// registry.try_get of the library, which isn't inlined here under its own name.
__forceinline Fade_1404C8870* TryGetFade(entt::registry& tRegistry, const entt::entity nEntity)
{
    entt::storage<Fade_1404C8870>& tPool = reinterpret_cast<Registry_1404C7860&>(tRegistry).Assure();
    return tPool.contains(nEntity) ? &tPool.get(nEntity) : nullptr;
}

struct Owner_1404C8870
{
    entt::registry* pRegistry;              // 0x00
};
struct Visit_1404C8870
{
    Owner_1404C8870* pOwner;                // 0x00
    float fStep;                            // 0x08

    __forceinline void operator()(const entt::entity nEntity, Lifetime_1404C8870& tLifetime) const
    {
        tLifetime.fSeconds -= fStep;
        if (tLifetime.fSeconds < 0.0f)
        {
            if (!tLifetime.bRemoved)
            {
                {
                    Command_1404C8870 tCommand;
                    World_14058D910* const pWorld = sub_000000014066B4D0();
                    sub_000000014066BB30(pWorld, (unsigned int)nEntity, reinterpret_cast<Command_14058D910*>(&tCommand), 0);
                }
                tLifetime.bRemoved = true;
            }
        }
        else if (tLifetime.fSeconds < 2.0f)
        {
            if (Fade_1404C8870* const pFade = TryGetFade(*pOwner->pRegistry, nEntity))
            {
                const float f = tLifetime.fSeconds * 0.5f;
                pFade->n18 = 0;
                pFade->f00 = f;
                pFade->f08 = f;
            }
        }
    }
};

// non-original: std::apply for this visitor, only to have it inlined as the original has it.
namespace std
{
__forceinline void apply(Visit_1404C8870& tVisit, const tuple<const entt::entity&, Lifetime_1404C8870&>& tPack)
{
    tVisit(get<0>(tPack), get<1>(tPack));
}
}

// 0x00000001404C8870
template void entt::basic_view<entt::entity, entt::exclude_t<>, Lifetime_1404C8870>::each<Visit_1404C8870>(Visit_1404C8870) const;

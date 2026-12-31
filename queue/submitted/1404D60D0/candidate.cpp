// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1404DD2E0
{
    void* pNode;                            // 0x00
    char a08[0x28];

    void Reset();   // 0x0000000140894290
};
template<> template<> entt::storage_traits<entt::entity, Component_1404DD2E0>::storage_type* entt::registry::assure<Component_1404DD2E0>();   // 0x00000001404DA110
template<> void entt::registry::remove_all(const entt::entity nEntity);   // 0x00000001404C5100
// iblis: differs EnTT's own name for it

struct LockedSharedPointer
{
    char a00[0x38];
    void sub_000000014066B210();   // 0x000000014066B210
    // iblis: differs its second parameter is a place in its frame that no caller sets
};
extern LockedSharedPointer g_0000000141D3A0D8;   // 0x0000000141D3A0D8
extern LockedSharedPointer g_0000000141D3A0A0;   // 0x0000000141D3A0A0

void sub_000000014066B320();   // 0x000000014066B320
void sub_000000014085E680();   // 0x000000014085E680
void* sub_000000014066B4D0();   // 0x000000014066B4D0
void sub_000000014066B5C0(void* pRegistry);   // 0x000000014066B5C0
struct Registry_14066BA20;
void sub_000000014066BA20(Registry_14066BA20* pRegistry);   // 0x000000014066BA20
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
void sub_00000001408171C0(Instance_14152C930* pInstance);   // 0x00000001408171C0

class Layer_1404D60D0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Close();                   // 0x20
};
struct Layers_1404D60D0
{
    Layer_1404D60D0** pData;                // 0x00
    unsigned long long nSize;               // 0x08

    Layer_1404D60D0** begin() const { return pData; }
    Layer_1404D60D0** end() const { return pData + nSize; }
};

// Closes the game's side of the renderer: lets go of the shared objects, closes every layer, carries out what the
// registry still has to do and takes out every effect with its entity.
// 0x00000001404D60D0
void sub_00000001404D60D0(const Layers_1404D60D0& tLayers)
{
    g_0000000141D3A0D8.sub_000000014066B210();
    g_0000000141D3A0A0.sub_000000014066B210();
    sub_000000014066B320();
    sub_000000014085E680();
    for (Layer_1404D60D0* pLayer : tLayers)
        pLayer->Close();
    sub_000000014066B5C0(sub_000000014066B4D0());
    sub_000000014066BA20(static_cast<Registry_14066BA20*>(sub_000000014066B4D0()));
    entt::registry& tRegistry = *static_cast<entt::registry*>(sub_000000014066B4D0());
    for (auto&& [nEntity, tComponent] : tRegistry.view<Component_1404DD2E0>().each())
    {
        tComponent.Reset();
        tRegistry.destroy(nEntity);
    }
    sub_00000001408171C0(sub_00000001407EA880());
}

// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <tuple>
#include <cstring>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

void* sub_000000014066B4D0();   // 0x000000014066B4D0
static __forceinline entt::registry& GetRegistry() { return *static_cast<entt::registry*>(sub_000000014066B4D0()); }

struct Camera;
struct CameraRef
{
    Camera* pCamera;                        // 0x00
};
// The tag of the camera that is in use.
struct ActiveCamera {};

template<> template<> entt::storage_traits<entt::entity, ActiveCamera>::storage_type* entt::registry::assure<ActiveCamera>();   // 0x000000014053A5B0
template<> template<> entt::storage_traits<entt::entity, CameraRef>::storage_type* entt::registry::assure<CameraRef>();   // 0x0000000140536B60
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

struct Visit_14083F630
{
    Camera*& pCamera;                       // 0x00
};
template<> template<> void entt::basic_view<entt::entity, entt::exclude_t<>, CameraRef>::each<Visit_14083F630>(Visit_14083F630) const;   // 0x000000014083F630

// EnTT's own bodies, written out only to have them inlined as the original has them (non-original).
template<> __forceinline void entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, ActiveCamera>>>::remove(entt::registry& tOwner, const entt::entity nEntity)
{
    destruction.publish(tOwner, nEntity);
    entt::basic_sparse_set<entt::entity>::remove(nEntity);
}
template<> template<> __forceinline void entt::registry::remove<ActiveCamera>(const entt::entity nEntity)
{
    assure<ActiveCamera>()->remove(*this, nEntity);
}

// Eight bytes by value that no caller sets. The function stores rcx in its home slot all the same, and builds the second view in
// that slot, which our compiler does only for a structure whose member is written.
struct Slot_140801EA0
{
    void* pPool;                            // 0x00
};

// Makes a camera the one in use: takes the tag off the entity that has it, and gives it to the one that holds the camera.
// 0x0000000140801EA0
void sub_0000000140801EA0(Slot_140801EA0 tSlot, Camera* pCamera)
{

    const auto tActive = GetRegistry().view<ActiveCamera>();
    if (tActive.begin() != tActive.end())
        GetRegistry().remove<ActiveCamera>(*tActive.begin());
    typedef entt::basic_view<entt::entity, entt::exclude_t<>, CameraRef> CameraView;
    const CameraView tCameras = GetRegistry().view<CameraRef>();
    memcpy(&tSlot, &tCameras, sizeof(tSlot));   // non-original: only to have the view in the slot
    reinterpret_cast<const CameraView&>(tSlot).each(Visit_14083F630{ pCamera });
}

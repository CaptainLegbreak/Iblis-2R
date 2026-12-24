// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::each: the smaller pool drives the visit of the entities
// that have both a marker and a placement, and passes them to the map. The link saw the body of the visit
// (0x1405AE580), so it stands here too.
#include <intrin.h>
#include <cstdint>
#include <cstring>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Ref{volatile long count;};struct Shared{Ref*ref;Shared(Ref*r):ref(r){_InterlockedIncrement(&ref->count);}~Shared(){if(_InterlockedExchangeAdd(&ref->count,-1)-1<=0)sub_0000000140BB4BD0()->Free(ref);}};union Payload_1409531A0{bool value;unsigned char representation[16];Payload_1409531A0(bool v):value(v){}};
#pragma pack(push,4)
struct Event{Shared shared;int kind;Payload_1409531A0 payload;Event(Ref*r,const Payload_1409531A0&p):shared(r),kind(0),payload(p){}};
#pragma pack(pop)
struct Owner{char gap[0x31];bool disabled;};
struct Owner_140953B10;struct Key_140953B10;
bool sub_0000000140953B10(Owner_140953B10*,Key_140953B10**,void*); // 0x0000000140953B10
struct Entry_140953F20;struct Array_140953F20;
Entry_140953F20* sub_0000000140953F20(Array_140953F20*,Entry_140953F20*); // 0x0000000140953F20
struct Point{float x,y,z;};
// noalias (non-original): link-time code generation knew that it keeps no pointer to the point.
__declspec(noalias) bool sub_0000000140953340(Owner*self,Ref**ref,const Point*value); // 0x0000000140953340
struct SharedBlock;
extern SharedBlock* g_0000000141E16940;   // 0x0000000141E16940
extern SharedBlock* g_0000000141E169A0;   // 0x0000000141E169A0
extern SharedBlock* g_0000000141E169C0;   // 0x0000000141E169C0

// The bool setter 0x1409531A0, inlined here.
__forceinline bool SetBool(Owner*self,Ref**ref,bool value){
    // non-original: alignas(8) stands in for the 8-byte slot the original gives each inlined call's flag
    alignas(8) bool probe=value;if(!sub_0000000140953B10(reinterpret_cast<Owner_140953B10*>(self),reinterpret_cast<Key_140953B10**>(ref),&probe)){if(!self->disabled){Payload_1409531A0 payload(value);Event event(*ref,payload);sub_0000000140953F20(reinterpret_cast<Array_140953F20*>(reinterpret_cast<char*>(self)+0x48),reinterpret_cast<Entry_140953F20*>(&event));}return false;}return true;}

struct Placement_1405AE580
{
    int nSlot;                              // 0x00
    int nLevel;                             // 0x04
    int unk0x08;                            // 0x08
};
struct Marker_1405AE580
{
    Owner* pProperties;                     // 0x00
    char pad08[0x10];
    int nSlot;                              // 0x18
    int nLevel;                             // 0x1C
    char pad20[0x10];
};
struct Pair_1405AE580
{
    Placement_1405AE580* pPlacement;        // 0x00
    Marker_1405AE580* pMarker;              // 0x08
};
struct Level_1405AE580
{
    char pad00[8];
    int nLevel;                             // 0x08
};
struct Map_1405AE580
{
    void* pUnused;                          // 0x00
    Level_1405AE580* pLevel;                // 0x08
    Point tOrigin;                          // 0x10

    __declspec(noinline) void Place(Pair_1405AE580* pPair);
};

// Moves a marker to its placement when the placement is on this map's level: flags a marker that was already
// placed as moved, stores the slot and level, sets its position from the map origin and flags it as placed.
// 0x00000001405AE580
void Map_1405AE580::Place(Pair_1405AE580* pPair)
{
    Placement_1405AE580* pPlacement = pPair->pPlacement;
    Marker_1405AE580* pMarker = pPair->pMarker;
    if (pPlacement->nLevel != pLevel->nLevel)
        return;
    if (pMarker->nSlot != -1)
        SetBool(pMarker->pProperties, reinterpret_cast<Ref**>(&g_0000000141E16940), true);
    pMarker->nLevel = pPlacement->nLevel;
    pMarker->nSlot = pPlacement->nSlot;
    sub_0000000140953340(pMarker->pProperties, reinterpret_cast<Ref**>(&g_0000000141E169C0), &tOrigin);
    SetBool(pMarker->pProperties, reinterpret_cast<Ref**>(&g_0000000141E169A0), true);
}

struct Visit_140593CF0 : Map_1405AE580
{
    void operator()(entt::entity nEntity, Marker_1405AE580& tMarker, Placement_1405AE580& tPlacement) const;
};

namespace std
{
inline void apply(Visit_140593CF0& tVisit, std::tuple<entt::entity, Marker_1405AE580&, Placement_1405AE580&>&& tPack)
{
    tVisit.Place(reinterpret_cast<Pair_1405AE580*>(&tPack));
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x0000000140593CF0
template void entt::basic_view<entt::entity, entt::exclude_t<>, Marker_1405AE580, Placement_1405AE580>::each(Visit_140593CF0) const;

// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_14058D910
{
    char aData[0x20];
    int bOff;                               // 0x20
    char aRest[0x0C];
};
using Pool_14058D910 = entt::basic_storage<Entity, Component_14058D910>;

struct Registry_1404DA110
{
    char unk0x00[0x30];
    unsigned int* pEntitiesBegin;           // 0x30
    unsigned int* pEntitiesEnd;             // 0x38

    Pool_14058D910& Assure();   // 0x00000001404DA110

    bool Valid(unsigned int nEntity) const
    {
        unsigned long long nPos = nEntity & 0xFFFFF;
        return nPos < (unsigned long long)(pEntitiesEnd - pEntitiesBegin) && pEntitiesBegin[nPos] == nEntity;
    }
};

struct World_14058D910
{
    char unk0x00[0x70];
    Registry_1404DA110* pRegistry;          // 0x70
};
World_14058D910* sub_000000014066B4D0();   // 0x000000014066B4D0
// iblis: differs the world, whose registry it holds

extern void* g_000000014164E310[];   // 0x000000014164E310

// An optional polymorphic command: the object (its vtable first) and whether one is held.
struct Command_14058D910
{
    void** pVtbl;                           // 0x00
    char aData[0x38];
    bool bHeld;                             // 0x40
};
void sub_000000014066BB30(World_14058D910* pWorld, unsigned int nEntity, Command_14058D910* pCommand, int nFlags);   // 0x000000014066BB30

struct Owner_14058D910
{
    char unk0x00[0x64];
    unsigned int nEntity;                   // 0x64
    int n68;                                // 0x68
};

// If the owner's entity is still alive: sets its component's off flag to the opposite of the given flag, sends the
// entity a command and lets go of the entity.
// 0x000000014058D910
void sub_000000014058D910(Owner_14058D910* pThis, const bool* pOn)
{
    World_14058D910* pWorld = sub_000000014066B4D0();
    unsigned int nEntity = pThis->nEntity;
    Registry_1404DA110* pRegistry = pWorld->pRegistry;
    if (pRegistry->Valid(nEntity))
    {
        Pool_14058D910& tPool = pRegistry->Assure();
        Command_14058D910 tCommand = {};
        Component_14058D910& tComponent = tPool.get((Entity)nEntity);
        tComponent.bOff = !*pOn;
        tCommand.pVtbl = g_000000014164E310;
        tCommand.bHeld = true;
        World_14058D910* pTarget = sub_000000014066B4D0();
        sub_000000014066BB30(pTarget, pThis->nEntity, &tCommand, 0);
        if (tCommand.bHeld)
            ((void (*)(Command_14058D910*, int))tCommand.pVtbl[0])(&tCommand, 0);
        pThis->nEntity = 0xFFFFF;
        pThis->n68 = -1;
    }
}

// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1405FC700
{
    char aData[0x20];
    int bOff;                               // 0x20
    char aRest[0x0C];
};
using Pool_1405FC700 = entt::basic_storage<Entity, Component_1405FC700>;

struct Registry_140548960
{
    char unk0x00[0x30];
    unsigned int* pEntitiesBegin;           // 0x30
    unsigned int* pEntitiesEnd;             // 0x38

    Pool_1405FC700& Assure();   // 0x0000000140548960

    bool Valid(unsigned int nEntity) const
    {
        unsigned long long nPos = nEntity & 0xFFFFF;
        return nPos < (unsigned long long)(pEntitiesEnd - pEntitiesBegin) && pEntitiesBegin[nPos] == nEntity;
    }
};

struct World_1405FC700
{
    char unk0x00[0x70];
    Registry_140548960* pRegistry;          // 0x70
};
World_1405FC700* sub_00000001406DB100();   // 0x00000001406DB100
// iblis: differs the world, whose registry it holds

extern void* g_000000014173AF38[];   // 0x000000014173AF38

// An optional polymorphic command: the object (its vtable first) and whether one is held.
struct Command_1405FC700
{
    void** pVtbl;                           // 0x00
    char aData[0x38];
    bool bHeld;                             // 0x40
};
void sub_00000001406DB760(World_1405FC700* pWorld, unsigned int nEntity, Command_1405FC700* pCommand, int nFlags);   // 0x00000001406DB760

struct Owner_1405FC700
{
    char unk0x00[0x64];
    unsigned int nEntity;                   // 0x64
    int n68;                                // 0x68
};

// If the owner's entity is still alive: sets its component's off flag to the opposite of the given flag, sends the
// entity a command and lets go of the entity.
// 0x00000001405FC700
void sub_00000001405FC700(Owner_1405FC700* pThis, const bool* pOn)
{
    World_1405FC700* pWorld = sub_00000001406DB100();
    unsigned int nEntity = pThis->nEntity;
    Registry_140548960* pRegistry = pWorld->pRegistry;
    if (pRegistry->Valid(nEntity))
    {
        Pool_1405FC700& tPool = pRegistry->Assure();
        Command_1405FC700 tCommand = {};
        Component_1405FC700& tComponent = tPool.get((Entity)nEntity);
        tComponent.bOff = !*pOn;
        tCommand.pVtbl = g_000000014173AF38;
        tCommand.bHeld = true;
        World_1405FC700* pTarget = sub_00000001406DB100();
        sub_00000001406DB760(pTarget, pThis->nEntity, &tCommand, 0);
        if (tCommand.bHeld)
            ((void (*)(Command_1405FC700*, int))tCommand.pVtbl[0])(&tCommand, 0);
        pThis->nEntity = 0xFFFFF;
        pThis->n68 = -1;
    }
}

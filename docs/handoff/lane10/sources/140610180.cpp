#include "D2Assert.h"

enum class Entity : unsigned int {};
struct Component_14054BED0
{
    void* pData;                                       // +0x00
    struct Unit_140610180* pUnit;                  // +0x08
};
struct Registry_140580010;
Component_14054BED0* sub_000000014054BED0(Registry_140580010* pRegistry, Entity nEntity);   // 0x000000014054BED0
void* sub_00000001406DB100();   // 0x00000001406DB100

struct Unit_0000000140130B20;
struct D2UnitStrc;
struct Record_140142370
{
    char _unk0x00[0x10];
    int nSound;                                        // +0x10
    char _unk0x14[0x18 - 0x14];
    int nFade;                                         // +0x18
    char _unk0x1C[0x28 - 0x1C];
    int nLoopSound;                                    // +0x28
    char _unk0x2C[0x30 - 0x2C];
    int nLoopFade;                                     // +0x30
};
int sub_0000000140140E60(Unit_0000000140130B20* pUnit);   // 0x0000000140140E60
Record_140142370* sub_0000000140140F20(Unit_0000000140130B20* pUnit);   // 0x0000000140140F20
int sub_0000000140283B00(D2UnitStrc* pUnit);   // 0x0000000140283B00
unsigned long long sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
// iblis: differs the caller keeps the sound's handle from rax

struct Unit_140610180
{
    char _unk0x00[0xC];
    int nMode;                                         // +0x0C
    char _unk0x10[0xC8 - 0x10];
    int nSoundFrame;                                   // +0xC8
};
struct SoundRow_140610180
{
    int nSound;                                        // +0x00
    int nUnk0x4;                                       // +0x04
};
extern SoundRow_140610180 g_00000001419E72B0[14];   // 0x00000001419E72B0
struct Clock_140610180
{
    char _unk0x00[0x14];
    int nFrame;                                        // +0x14
};
extern Clock_140610180* g_0000000141E11688;   // 0x0000000141E11688
#pragma pack(push, 4)
struct Playing_140610180
{
    char _unk0x00[0xC];
    unsigned long long nHandle;                        // +0x0C
    char _unk0x14[0x24 - 0x14];
    int nFade;                                         // +0x24
};
#pragma pack(pop)
struct PlayingList_140610180
{
    Playing_140610180** ppData;                    // +0x00
    unsigned long long nSize;                          // +0x08

    Playing_140610180** begin() { return ppData; }
    Playing_140610180** end() { return ppData + nSize; }
};
extern PlayingList_140610180 g_0000000141E122A0;   // 0x0000000141E122A0

struct Registry_140610180
{
    char _unk0x00[0x30];
    Entity* pEntities;                                 // +0x30
    Entity* pEntitiesEnd;                              // +0x38

    bool Valid(Entity nEntity) const
    {
        const unsigned long long nPosition = static_cast<unsigned int>(nEntity) & 0xFFFFF;
        return nPosition < static_cast<unsigned long long>(pEntitiesEnd - pEntities) && pEntities[nPosition] == nEntity;
    }
};

inline int GetHitSound_140610180(int nClass)
{
    D2_ASSERT(static_cast<unsigned int>(nClass) < 14);
    return g_00000001419E72B0[nClass].nSound;
}

// Plays the sound of an entity's unit: the hit sound of a player's weapon, or the monster's own.
// 0x140610180
unsigned long long sub_0000000140610180(Entity nEntity)
{
    unsigned long long nHandle = 0;
    Registry_140610180* const pRegistry = static_cast<Registry_140610180*>(sub_00000001406DB100());
    if (pRegistry->Valid(nEntity))
    {
        Component_14054BED0* const pComponent = sub_000000014054BED0(reinterpret_cast<Registry_140580010*>(pRegistry), nEntity);
        if (pComponent && pComponent->pUnit)
        {
            Unit_140610180* const pUnit = pComponent->pUnit;
            const int nType = sub_0000000140140E60(reinterpret_cast<Unit_0000000140130B20*>(pUnit));
            if (nType == 0)
            {
                nHandle = sub_000000014010F530(GetHitSound_140610180(sub_0000000140283B00(reinterpret_cast<D2UnitStrc*>(pUnit)) & 0xF), pUnit, nullptr, nullptr, false);
                pUnit->nSoundFrame = g_0000000141E11688->nFrame;
                return nHandle;
            }
            if (nType == 1)
            {
                const Record_140142370* const pRecord = sub_0000000140140F20(reinterpret_cast<Unit_0000000140130B20*>(pUnit));
                if (pRecord)
                {
                    int nSound;
                    int nFade;
                    if (pUnit->nMode == 4)
                    {
                        nSound = pRecord->nSound;
                        nFade = pRecord->nFade;
                    }
                    else
                    {
                        nSound = pRecord->nLoopSound;
                        nFade = pRecord->nLoopFade;
                    }
                    nHandle = sub_000000014010F530(nSound, pUnit, nullptr, nullptr, false);
                    if (nHandle)
                    {
                        for (Playing_140610180* pPlaying : g_0000000141E122A0)
                        {
                            if (pPlaying->nHandle == nHandle)
                            {
                                pPlaying->nFade = nFade;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    return nHandle;
}

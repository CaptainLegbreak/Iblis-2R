#include "D2Assert.h"

enum class Entity : unsigned int {};
struct Component_1404DD630
{
    void* pData;                                       // +0x00
    struct Unit_1405A11A0* pUnit;                  // +0x08
};
struct Registry_140511600;
Component_1404DD630* sub_00000001404DD630(Registry_140511600* pRegistry, Entity nEntity);   // 0x00000001404DD630
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct Unit_000000014010F610;
struct D2UnitStrc;
struct Record_14011CF50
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
int sub_000000014011BA40(Unit_000000014010F610* pUnit);   // 0x000000014011BA40
Record_14011CF50* sub_000000014011BB00(Unit_000000014010F610* pUnit);   // 0x000000014011BB00
int sub_000000014023CB60(D2UnitStrc* pUnit);   // 0x000000014023CB60
unsigned long long sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
// iblis: differs the caller keeps the sound's handle from rax

struct Unit_1405A11A0
{
    char _unk0x00[0xC];
    int nMode;                                         // +0x0C
    char _unk0x10[0xC8 - 0x10];
    int nSoundFrame;                                   // +0xC8
};
struct SoundRow_1405A11A0
{
    int nSound;                                        // +0x00
    int nUnk0x4;                                       // +0x04
};
extern SoundRow_1405A11A0 g_00000001418F8250[14];   // 0x00000001418F8250
struct Clock_1405A11A0
{
    char _unk0x00[0x14];
    int nFrame;                                        // +0x14
};
extern Clock_1405A11A0* g_0000000141D22448;   // 0x0000000141D22448
#pragma pack(push, 4)
struct Playing_1405A11A0
{
    char _unk0x00[0xC];
    unsigned long long nHandle;                        // +0x0C
    char _unk0x14[0x24 - 0x14];
    int nFade;                                         // +0x24
};
#pragma pack(pop)
struct PlayingList_1405A11A0
{
    Playing_1405A11A0** ppData;                    // +0x00
    unsigned long long nSize;                          // +0x08

    Playing_1405A11A0** begin() { return ppData; }
    Playing_1405A11A0** end() { return ppData + nSize; }
};
extern PlayingList_1405A11A0 g_0000000141D23060;   // 0x0000000141D23060

struct Registry_1405A11A0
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

inline int GetHitSound_1405A11A0(int nClass)
{
    D2_ASSERT(static_cast<unsigned int>(nClass) < 14);
    return g_00000001418F8250[nClass].nSound;
}

// Plays the sound of an entity's unit: the hit sound of a player's weapon, or the monster's own.
// 0x1405A11A0
unsigned long long sub_00000001405A11A0(Entity nEntity)
{
    unsigned long long nHandle = 0;
    Registry_1405A11A0* const pRegistry = static_cast<Registry_1405A11A0*>(sub_000000014066B4D0());
    if (pRegistry->Valid(nEntity))
    {
        Component_1404DD630* const pComponent = sub_00000001404DD630(reinterpret_cast<Registry_140511600*>(pRegistry), nEntity);
        if (pComponent && pComponent->pUnit)
        {
            Unit_1405A11A0* const pUnit = pComponent->pUnit;
            const int nType = sub_000000014011BA40(reinterpret_cast<Unit_000000014010F610*>(pUnit));
            if (nType == 0)
            {
                nHandle = sub_00000001400F0180(GetHitSound_1405A11A0(sub_000000014023CB60(reinterpret_cast<D2UnitStrc*>(pUnit)) & 0xF), pUnit, nullptr, nullptr, false);
                pUnit->nSoundFrame = g_0000000141D22448->nFrame;
                return nHandle;
            }
            if (nType == 1)
            {
                const Record_14011CF50* const pRecord = sub_000000014011BB00(reinterpret_cast<Unit_000000014010F610*>(pUnit));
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
                    nHandle = sub_00000001400F0180(nSound, pUnit, nullptr, nullptr, false);
                    if (nHandle)
                    {
                        for (Playing_1405A11A0* pPlaying : g_0000000141D23060)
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

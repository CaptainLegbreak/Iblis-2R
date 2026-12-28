#include "D2Assert.h"
void* sub_000000014066B4D0();   // 0x000000014066B4D0
enum class Entity : unsigned int {};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                         // 0x0C
    char pad10[0xB8];
    int nSoundFrame;                        // 0xC8
};
struct Component_1404DD630
{
    void* p00;                              // 0x00
    D2UnitStrc* pId;                      // 0x08
};
struct Registry_140511600
{
    char pad00[0x30];
    Entity* pFirst;                         // 0x30
    Entity* pLast;                          // 0x38

    bool valid(Entity nEntity) const
    {
        const unsigned long long nAt = static_cast<unsigned int>(nEntity) & 0xFFFFF;
        return nAt < static_cast<unsigned long long>(pLast - pFirst) && pFirst[nAt] == nEntity;
    }
};
Component_1404DD630* sub_00000001404DD630(Registry_140511600* pRegistry, Entity nEntity);   // 0x00000001404DD630
int sub_000000014011BA40(D2UnitStrc* pId);   // 0x000000014011BA40
// iblis: differs the record is a unit here
int sub_000000014023CB60(D2UnitStrc* pId);   // 0x000000014023CB60
struct HitClassSound
{
    int nSound;                             // 0x00
    int n04;                                // 0x04
};
extern HitClassSound g_00000001418F8250[];   // 0x00000001418F8250
void* SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
// iblis: differs the callee leaves the sound it started in rax, and this one hands it on
struct MonSoundsRecord
{
    char pad00[0x10];
    int nWeapon1;                            // 0x10
    char pad14[4];
    int nWeapon1Volume;                           // 0x18
    char pad1C[0x0C];
    int nWeapon2;                            // 0x28
    char pad2C[4];
    int nWeapon2Volume;                           // 0x30
};
MonSoundsRecord* sub_000000014011BB00(D2UnitStrc* pId);   // 0x000000014011BB00
// iblis: differs the same unit and record, under the types this unit uses
struct Settings_077F30
{
    char pad00[0x14];
    int nTick;                              // 0x14
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
#pragma pack(push, 4)
struct Entry_1405A1630
{
    char pad00[0x0C];
    void* pKey;                             // 0x0C
    char pad14[0x10];
    int nVolume;                            // 0x24
};
#pragma pack(pop)
extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;   // 0x0000000141D23068
inline void SetVolume_1405A11A0(void* pSound, int nVolume)
{
    if (!pSound)
        return;
    for (Entry_1405A1630** pp = g_0000000141D23060, **ppEnd = pp + g_0000000141D23068; pp != ppEnd; ++pp)
    {
        if ((*pp)->pKey == pSound)
        {
            (*pp)->nVolume = nVolume;
            return;
        }
    }
}

inline void* PlayPlayer(D2UnitStrc* pId)
{
    const unsigned int nClass = sub_000000014023CB60(pId) & 0xF;
    D2_ASSERT(nClass < 14);
    return SOUNDINST_PlaySound(g_00000001418F8250[nClass].nSound, pId, nullptr, nullptr, false);
}
inline void* PlayMonster(D2UnitStrc* pId)
{
    void* pSound = nullptr;
    MonSoundsRecord* pRecord = sub_000000014011BB00(pId);
    if (pRecord)
    {
        int nSound, nVolume;
        if (pId->mode == 4)
        {
            nSound = pRecord->nWeapon1;
            nVolume = pRecord->nWeapon1Volume;
        }
        else
        {
            nSound = pRecord->nWeapon2;
            nVolume = pRecord->nWeapon2Volume;
        }
        pSound = SOUNDINST_PlaySound(nSound, pId, nullptr, nullptr, false);
        SetVolume_1405A11A0(pSound, nVolume);
    }
    return pSound;
}
inline D2UnitStrc* GetUnit(Entity nEntity)
{
    Registry_140511600* pRegistry = static_cast<Registry_140511600*>(sub_000000014066B4D0());
    if (!pRegistry->valid(nEntity))
        return nullptr;
    Component_1404DD630* pComponent = sub_00000001404DD630(pRegistry, nEntity);
    return pComponent ? pComponent->pId : nullptr;
}

inline void* PlayUnit(D2UnitStrc* pId)
{
    const int nKind = sub_000000014011BA40(pId);
    if (nKind == 0)
    {
        void* pSound = PlayPlayer(pId);
        pId->nSoundFrame = g_0000000141D22448->nTick;
        return pSound;
    }
    if (nKind == 1)
        return PlayMonster(pId);
    return nullptr;
}

// Plays the sound of a unit's attack.
// 0x00000001405A11A0
void* sub_00000001405A11A0(Entity nEntity)
{
    void* pSound = nullptr;
    D2UnitStrc* pId = GetUnit(nEntity);
    if (pId)
        pSound = PlayUnit(pId);
    return pSound;
}

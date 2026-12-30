#include <string.h>
#include <stddef.h>

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
};

#pragma pack(push, 4)
struct EventArgs_1400E19A0
{
    unsigned long long nSkill;              // 0x00
    union { int nLevel; long long n08; };   // 0x08
    union { int nMode; long long n10; };    // 0x10
    union { int nX; long long n18; };       // 0x18
    union { int nOffset; long long n20; };  // 0x20
    union { int nParam; long long n28; };   // 0x28
    union { int nFlag; long long n30; };    // 0x30
    unsigned char nCount;                   // 0x38
    unsigned char nKind;                    // 0x39
    int nPosX;                              // 0x3C
    int nPosY;                              // 0x40
    int aTargets[15];                       // 0x44
};
#pragma pack(pop)

#pragma pack(push, 1)
struct Event_1400E19A0
{
    unsigned char aHeader[6];
    unsigned int nSkill;                    // 0x06
    unsigned char nLevel;                   // 0x0A
    unsigned short nTileX;                  // 0x0B
    unsigned short nTileY;                  // 0x0D
    unsigned short nX;                      // 0x0F
    unsigned short nY;                      // 0x11
    unsigned short nPad;
    unsigned char nCount;
    unsigned char nKind;
    int aTargets[1];
};
#pragma pack(pop)

void sub_00000001400B2F80(void* pObject, unsigned short nFirst, unsigned short nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400B2F80
// iblis: differs the two positions are 16-bit here: the setup of the call shows the zero extension of a short argument
struct Event_1400CF410;
void sub_00000001400D8320(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400D8320
// iblis: differs this unit declares it on its own view of the same types
void MONSTER_HandleMonsterCommand(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400BA4F0
void sub_00000001400CF410(int nEvent, D2UnitStrc* pUnit, Event_1400CF410* pEvent);   // 0x00000001400CF410

static __forceinline void UNITS_HandleEvent(int nEvent, D2UnitStrc* pUnit, void* pArgs, int nValue, int nAltValue)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
        sub_00000001400D8320(nEvent, pUnit, pArgs, nValue);
        break;
    case 1:
        MONSTER_HandleMonsterCommand(nEvent, pUnit, pArgs, nAltValue);
        break;
    case 2:
        sub_00000001400CF410(nEvent, pUnit, static_cast<Event_1400CF410*>(pArgs));
        break;
    }
}

// Unpacks a unit event with a list of targets, applies the event's position to the unit, then hands the event on.
// 0x00000001400E19A0
void sub_00000001400E19A0(D2UnitStrc* pUnit, const Event_1400E19A0* pEvent)
{
    const unsigned int nSkill = pEvent->nSkill;
    const unsigned short nTileX = pEvent->nTileX;
    const unsigned short nTileY = pEvent->nTileY;
    const unsigned short nX = pEvent->nX;
    const unsigned short nY = pEvent->nY;
    if (!pUnit)
        return;
    EventArgs_1400E19A0 tArgs;
    memset(&tArgs, 0, offsetof(EventArgs_1400E19A0, aTargets));
    memset(tArgs.aTargets, 0, sizeof(tArgs.aTargets));
    tArgs.nSkill = nSkill;
    tArgs.nLevel = -1;
    tArgs.nMode = nTileX;
    tArgs.nX = nTileY;
    tArgs.nOffset = pEvent->nLevel;
    const unsigned char nCount = pEvent->nCount;
    tArgs.nCount = nCount;
    tArgs.nKind = pEvent->nKind;
    tArgs.nPosX = nX;
    tArgs.nPosY = nY;
    memcpy(tArgs.aTargets, pEvent->aTargets, nCount * sizeof(int));
    sub_00000001400B2F80(pUnit, nX, nY, 0, 0, 0);
    UNITS_HandleEvent(0x15, pUnit, &tArgs, 1, 1);
}

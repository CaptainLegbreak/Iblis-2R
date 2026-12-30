#include "D2Assert.h"
#include <string.h>
#include <stddef.h>

struct D2UnitStrc;

#pragma pack(push, 4)
struct EventArgs_1400DF030
{
    union { int nSkill; long long n00; };   // 0x00
    union { int nLevel; long long n08; };   // 0x08
    unsigned long long nMode;               // 0x10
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
struct Event_1400DF030
{
    unsigned char aHeader[5];
    unsigned char nEvent;                   // 0x05
    unsigned short nX;                      // 0x06
    unsigned short nY;                      // 0x08
    unsigned char nSkill;                   // 0x0A
    int nLevel;                             // 0x0B
    unsigned char nMode;                    // 0x0F
    unsigned char nFlag;                    // 0x10
    unsigned char nArgX;                    // 0x11
    short nOffset;                          // 0x12
    unsigned char nParam;                   // 0x14
    unsigned char nCount;                   // 0x15
    unsigned char nKind;                    // 0x16
    int aTargets[1];                        // 0x17
};
#pragma pack(pop)

void sub_00000001400B2F80(void* pObject, unsigned short nFirst, unsigned short nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400B2F80
// iblis: differs the object is the event's unit here
struct EventArgs_1400B5960;
int sub_00000001400B5960(int nEvent, D2UnitStrc* pUnit, EventArgs_1400B5960* pArgs, int nValue, int nAltValue);   // 0x00000001400B5960

// Unpacks the wide form of a unit event with a list of targets, applies the event's position to the unit, then hands the event on.
// 0x00000001400DF030
void sub_00000001400DF030(D2UnitStrc* pUnit, const Event_1400DF030* pEvent)
{
    const int nLevel = pEvent->nLevel;
    const unsigned short nX = pEvent->nX;
    const unsigned short nY = pEvent->nY;
    D2_ASSERT(pUnit);
    EventArgs_1400DF030 tArgs;
    memset(&tArgs, 0, offsetof(EventArgs_1400DF030, aTargets));
    memset(tArgs.aTargets, 0, sizeof(tArgs.aTargets));
    tArgs.nSkill = pEvent->nSkill;
    tArgs.nLevel = nLevel;
    tArgs.nMode = pEvent->nMode;
    tArgs.nX = pEvent->nArgX;
    tArgs.nOffset = pEvent->nOffset;
    tArgs.nParam = pEvent->nParam;
    tArgs.nFlag = pEvent->nFlag;
    const unsigned char nCount = pEvent->nCount;
    tArgs.nCount = nCount;
    tArgs.nKind = pEvent->nKind;
    tArgs.nPosX = nX;
    tArgs.nPosY = nY;
    memcpy(tArgs.aTargets, pEvent->aTargets, nCount * sizeof(int));
    sub_00000001400B2F80(pUnit, nX, nY, 0, 0, 0);
    sub_00000001400B5960(pEvent->nEvent, pUnit, (EventArgs_1400B5960*)&tArgs, 1, 1);
}

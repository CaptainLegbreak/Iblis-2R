#include "D2Assert.h"
#include <string.h>

struct D2UnitStrc;

#pragma pack(push, 1)
struct EventArgs_1400FB070
{
    int nSkill, nZero04;                    // 0x00
    int nLevel, nZero0C;                    // 0x08
    unsigned long long nMode;               // 0x10
    int nX, nZero1C;                        // 0x18
    int nOffset, nZero24;                   // 0x20
    int nParam, nZero2C;                    // 0x28
    int nFlag, nZero34;                     // 0x30
    unsigned char nCount;                   // 0x38
    unsigned char nKind;                    // 0x39
    unsigned short nZero3A;                 // 0x3A
    int nPosX;                              // 0x3C
    int nPosY;                              // 0x40
    int aTargets[15];                       // 0x44

    EventArgs_1400FB070() : nZero04(0), nZero0C(0), nZero1C(0), nZero24(0), nZero2C(0), nZero34(0), nZero3A(0), aTargets{} {}

};

struct Event_1400FB070
{
    unsigned char aHeader[5];
    unsigned char nEvent;                   // 0x05
    unsigned short nSkill;                  // 0x06
    unsigned short nLevel;                  // 0x08
    unsigned short wX;                      // 0x0A
    unsigned short wY;                      // 0x0C
    unsigned char nMode;                    // 0x0E
    unsigned char nFlag;                    // 0x0F
    unsigned char nX;                       // 0x10
    short nOffset;                          // 0x11
    unsigned char nParam;                   // 0x13
    unsigned char nCount;                   // 0x14
    unsigned char nKind;                    // 0x15
    int aTargets[1];                        // 0x16
};
#pragma pack(pop)

void sub_00000001400CA530(void* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400CA530
// iblis: differs the object is the event's unit here
struct EventArgs_1400CCE90;
int sub_00000001400CCE90(int nEvent, D2UnitStrc* pUnit, EventArgs_1400CCE90* pArgs, int nValue, int nAltValue);   // 0x00000001400CCE90

struct B { unsigned x : 16; unsigned y : 16; };
struct P { unsigned short x, y; };
static __forceinline void Move(D2UnitStrc* pUnit, const Event_1400FB070* pEvent) { sub_00000001400CA530(pUnit, pEvent->wX, pEvent->wY, 0, 0, 0); }
// Unpacks a unit event with a list of targets, applies the event's position to the unit, then hands the event on.
// 0x00000001400FB070
void sub_00000001400FB070(D2UnitStrc* pUnit, const Event_1400FB070* pEvent)
{

    D2_ASSERT(pUnit);
    unsigned char nCount = pEvent->nCount;
    EventArgs_1400FB070 tArgs;
    tArgs.nSkill = pEvent->nSkill;
    tArgs.nLevel = pEvent->nLevel;
    tArgs.nMode = pEvent->nMode;
    tArgs.nX = pEvent->nX;
    tArgs.nOffset = pEvent->nOffset;
    tArgs.nParam = pEvent->nParam;
    tArgs.nFlag = pEvent->nFlag;

    tArgs.nCount = (unsigned char)nCount;
    tArgs.nKind = pEvent->nKind;

    tArgs.nPosX = pEvent->wX;
    tArgs.nPosY = pEvent->wY;

    memcpy(tArgs.aTargets, pEvent->aTargets, nCount * sizeof(int));
    sub_00000001400CA530(pUnit, *(unsigned*)&pEvent->wX & 0xFFFF, *(unsigned*)&pEvent->wX >> 16, 0, 0, 0);
    sub_00000001400CCE90(pEvent->nEvent, pUnit, (EventArgs_1400CCE90*)&tArgs, 1, 1);
}

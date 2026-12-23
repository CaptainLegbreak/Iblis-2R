#include "D2Assert.h"

struct PathDynamic_1401CF8E0
{
    unsigned short r0;                      // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short r4;                      // 0x04
    unsigned short wPosY;                   // 0x06
    char gap8[8];                           // 0x08
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int nId;                                // 0x08
    char gap0C[0x2C];                       // 0x0C
    union
    {
        PathDynamic_1401CF8E0* pDynamicPath; // 0x38
        void* pPath;
    };
    unsigned long long p40;                 // 0x40
    char gap48[4];                          // 0x48
    int nFrame48;                           // 0x4C
    char gap50[0x0C];                       // 0x50
    int nFrame5C;                           // 0x5C
    char gap60[0xC4];                       // 0x60
    unsigned int dwFlagEx;                  // 0x124
};

struct Unit_140076480;
struct Room_140076480;
struct PointU_14028BD30 { unsigned int x, y; };
struct PointI_14028BD30 { int x, y; };
struct Mover_14026C0B0;

struct Event_1401CF8E0
{
    D2UnitStrc* pTarget;                    // 0x00
    int nState;                             // 0x08
    int nPad;                               // 0x0C
    D2UnitStrc* pAltTarget;                 // 0x10
    int nId1;                               // 0x18
    int nId2;                               // 0x1C
    int nPad2;                              // 0x20
};

Room_140076480* sub_0000000140076480(Unit_140076480* pUnit); // 0x0000000140076480
int sub_0000000140295E20(D2UnitStrc* pUnit, int nFrame); // 0x0000000140295E20
int sub_0000000140283B00(D2UnitStrc* pUnit); // 0x0000000140283B00
void sub_000000014010F530(int nValue, D2UnitStrc* pUnit, int nA, int nB, char nC); // 0x000000014010F530
int sub_0000000140282B00(D2UnitStrc* pUnit); // 0x0000000140282B00
void sub_00000001401B82C0(D2UnitStrc* pUnit, int nA, int nB, int nC, int nD, void* pCallback, Event_1401CF8E0* pEvent, int nE); // 0x00000001401B82C0
void sub_00000001401B8EC0(); // 0x00000001401B8EC0
void sub_000000014027EC60(D2UnitStrc* pUnit, D2UnitStrc* pTarget); // 0x000000014027EC60
void sub_000000014028BD30(PointU_14028BD30 from, PointU_14028BD30 to, PointI_14028BD30* pStep, unsigned int* pDirection); // 0x000000014028BD30
void sub_000000014026C0B0(Mover_14026C0B0* pMover, float fDirection); // 0x000000014026C0B0
extern int g_00000001419E72B0[]; // 0x00000001419E72B0
extern "C" void* memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memcpy)

static __forceinline void Direction_1401CF8E0(PathDynamic_1401CF8E0* pPath, int nX, int nY)
{
    PointU_14028BD30 to{(static_cast<unsigned>(nX) << 16) + 0x8000u, (static_cast<unsigned>(nY) << 16) + 0x8000u};
    PointU_14028BD30 from;
    memcpy(&from, pPath, sizeof(from));
    PointI_14028BD30 step;
    unsigned int nDirection;
    sub_000000014028BD30(from, to, &step, &nDirection);
    sub_000000014026C0B0(reinterpret_cast<Mover_14026C0B0*>(pPath), static_cast<float>(static_cast<unsigned char>(nDirection)));
}

// 0x00000001401CF8E0
int sub_00000001401CF8E0(D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = reinterpret_cast<D2UnitStrc*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(pUnit)));
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    PathDynamic_1401CF8E0* pPath = pUnit->pDynamicPath;
    int nFrame = (pUnit->p40 != 0 ? pUnit->nFrame48 : pUnit->nFrame5C) >> 8;
    if (nFrame < sub_0000000140295E20(pUnit, nFrame))
    {
        int nIndex = sub_0000000140283B00(pUnit) & 0xF;
        D2_ASSERT(nIndex < 0xE);
        sub_000000014010F530(g_00000001419E72B0[nIndex], pUnit, 4, 0, 0);
    }
    else
    {
        pUnit->dwFlagEx |= 0x40;
        int nValue = sub_0000000140282B00(pUnit);
        Event_1401CF8E0 tEvent = {};
        tEvent.nState = -1;
        tEvent.nId1 = pTarget ? pTarget->nId : -1;
        tEvent.nId2 = tEvent.nId1;
        sub_00000001401B82C0(pUnit, 0, 0, nValue + 4, 0x10A283, reinterpret_cast<void*>(&sub_00000001401B8EC0), &tEvent, 0);
        if (!tEvent.pTarget)
            tEvent.pTarget = tEvent.pAltTarget;
        pTarget = tEvent.pTarget;
        if (pTarget)
            sub_000000014027EC60(pUnit, pTarget);
    }
    if (pTarget && pPath)
    {
        int nX;
        int nY;
        if (pTarget->dwUnitType == 2 || pTarget->dwUnitType == 4 || pTarget->dwUnitType == 5)
        {
            nX = pTarget->pDynamicPath->nStaticX;
            nY = pTarget->pDynamicPath->nStaticY;
        }
        else if (pTarget->pDynamicPath)
        {
            nX = pTarget->pDynamicPath->wPosX;
            nY = pTarget->pDynamicPath->wPosY;
        }
        else
        {
            nX = 0;
            nY = 0;
        }
        Direction_1401CF8E0(pPath, nX, nY);
    }
    return 1;
}

#include "D2Assert.h"

struct Info_1403E4760
{
    char _unk0x00[0x208];
    unsigned char nLevel;           // 0x208
};

struct Path_1403E4760
{
    char _unk0x00[0x18];
    Info_1403E4760** ppInfo;        // 0x18
};

struct Unit_1403E49D0
{
    char _unk0x00[0x40];
    void* pTarget;                  // 0x40
    char _unk0x48[0x04];
    unsigned int nFrame;            // 0x4C
    unsigned int nFrameCopy;        // 0x50
    char _unk0x54[0xAC];
    Path_1403E4760* pPath;          // 0x100
};

typedef void (*Handler_1403E4760)(void* pContext, Unit_1403E49D0* pUnit);

struct ModeEntry_1403E49D0
{
    char _unk0x00[0x08];
    Handler_1403E4760 pfnStart;     // 0x08
};

ModeEntry_1403E49D0* sub_00000001403E4600(Unit_1403E49D0* pUnit, int nMode);   // 0x00000001403E4600
void sub_00000001403E3C20(void* pContext, Unit_1403E49D0* pUnit);   // 0x00000001403E3C20

// When the mode's start handler is the default one and the unit has no target, keeps only the low byte of its frame.
// 0x00000001403E4760
void sub_00000001403E4760(Unit_1403E49D0* pUnit, int nMode)
{
    if (sub_00000001403E4600(pUnit, nMode)->pfnStart != sub_00000001403E3C20)
        return;

    D2_ASSERT(pUnit);

    Info_1403E4760* pInfo = pUnit->pPath && pUnit->pPath->ppInfo ? *pUnit->pPath->ppInfo : nullptr;
    if (!pUnit->pTarget && (!pInfo || pInfo->nLevel > 1))
    {
        pUnit->nFrame &= 0xFF;
        pUnit->nFrameCopy = pUnit->nFrame;
    }
}

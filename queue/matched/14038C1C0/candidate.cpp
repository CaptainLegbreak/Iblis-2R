#include "D2Assert.h"

struct Info_14038C1C0
{
    char _unk0x00[0x208];
    unsigned char nLevel;           // 0x208
};

struct Path_14038C1C0
{
    char _unk0x00[0x18];
    Info_14038C1C0** ppInfo;        // 0x18
};

struct Unit_14038C430
{
    char _unk0x00[0x40];
    void* pTarget;                  // 0x40
    char _unk0x48[0x04];
    unsigned int nFrame;            // 0x4C
    unsigned int nFrameCopy;        // 0x50
    char _unk0x54[0xAC];
    Path_14038C1C0* pPath;          // 0x100
};

typedef void (*Handler_14038C1C0)(void* pContext, Unit_14038C430* pUnit);

struct ModeEntry_14038C430
{
    char _unk0x00[0x08];
    Handler_14038C1C0 pfnStart;     // 0x08
};

ModeEntry_14038C430* sub_000000014038C060(Unit_14038C430* pUnit, int nMode);   // 0x000000014038C060
void sub_000000014038B7C0(void* pContext, Unit_14038C430* pUnit);   // 0x000000014038B7C0

// When the mode's start handler is the default one and the unit has no target, keeps only the low byte of its frame.
// 0x000000014038C1C0
void sub_000000014038C1C0(Unit_14038C430* pUnit, int nMode)
{
    if (sub_000000014038C060(pUnit, nMode)->pfnStart != sub_000000014038B7C0)
        return;

    D2_ASSERT(pUnit);

    Info_14038C1C0* pInfo = pUnit->pPath && pUnit->pPath->ppInfo ? *pUnit->pPath->ppInfo : nullptr;
    if (!pUnit->pTarget && (!pInfo || pInfo->nLevel > 1))
    {
        pUnit->nFrame &= 0xFF;
        pUnit->nFrameCopy = pUnit->nFrame;
    }
}

#include "D2Assert.h"
struct D2GameStrc;
struct D2DynamicPathStrc;
struct D2UnitStrc
{
    int type;
    int classId;
    int id;
    unsigned int mode;
    void* data;
    char _unk0x18[0x20];
    D2DynamicPathStrc* pDynamicPath;
    char _unk0x40[0xE4];
    unsigned int flags;
};
int sub_0000000140479140(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140479140
void sub_000000014026CC80(D2DynamicPathStrc* pPath, int nFlags);   // 0x000000014026CC80

// For a player unit: resets it, clears flag bits 1-3 and sets path flag 0x100. Returns whether it did.
// 0x0000000140463700
int sub_0000000140463700(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->type != 1)
    {
        return 0;
    }
    sub_0000000140479140(pGame, pUnit);
    pUnit->flags &= ~0xEu;
    D2_ASSERT(pUnit->type != 5);
    sub_000000014026CC80(pUnit->pDynamicPath, 0x100);
    return 1;
}

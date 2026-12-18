// Source/D2Common/Path/PathMisc.cpp
// Path callback: clears the path's +0x30 count, stores the argument's +0x04 value at +0xC8 and passes that slot to
// 0x1403C5500; returns 1. Written from the disassembly.

struct sub_00000001403AA840_Path
{
    char _unk0x00[0x30];
    int nCount;                                      // +0x30
    char _unk0x34[0x94];
    int nValue;                                      // +0xC8
};

struct sub_00000001403AA840_Arg
{
    char _unk0x00[0x4];
    int nValue;                                      // +0x04
    char _unk0x08[0x30];
    sub_00000001403AA840_Path* pPath;                // +0x38
};

void sub_00000001403C5500(sub_00000001403AA840_Path* pPath, int* pValue);   // 0x00000001403C5500

// 0x00000001403AA840
int sub_00000001403AA840(sub_00000001403AA840_Arg* pArg)
{
    sub_00000001403AA840_Path* pPath = pArg->pPath;
    pPath->nCount = 0;
    int* pValue = &pPath->nValue;
    *pValue = pArg->nValue;
    sub_00000001403C5500(pPath, pValue);
    return 1;
}
